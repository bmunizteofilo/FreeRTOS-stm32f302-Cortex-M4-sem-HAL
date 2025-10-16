# STM32F302R8 + FreeRTOS (CMSIS only)

Projeto mínimo para **STM32F302R8** usando **apenas CMSIS** (sem HAL) e o **kernel do FreeRTOS** (direto do site).  
Mostra **clock externo 12 MHz → 72 MHz via PLL**, saída de **MCO em PA8**, e **duas tasks** que piscam **PB13 (100 ms)** e **PA5 (500 ms)**.

> Objetivo: aprender **registro por registro**, entender o que o HAL esconde, e dominar o **port do FreeRTOS em Cortex-M4F**.

---

## Por que aprender assim (sem HAL)?

**Pontos positivos**
- 🔍 **Controle total** do hardware (RCC, FLASH, GPIO, NVIC) e do **clock tree**.
- ⚡ **Baixo overhead** e binários menores.
- 🧠 **Entendimento profundo** do port do FreeRTOS (SysTick, SVC, PendSV).
- 🔁 **Portabilidade consciente**: você sabe o que precisa alterar ao migrar de MCU.

**Pontos negativos**
- ⏳ **Mais código e leitura de RM** (Reference Manual).
- 🧪 **Mais responsabilidade** por **latência**, **esperas**, **tempo de estabilização do PLL**, **wait states** da FLASH, etc.
- 🧰 **Drivers próprios** para tudo (GPIO, UART, SPI…), o que toma tempo.

Se sua meta é aprender a fundo **microcontroladores + RTOS**, esse caminho vale muito a pena. Para projetos comerciais rápidos, HAL pode ser mais produtivo.

---

## Hardware/Software

- **MCU**: STM32F302R8 (Nucleo-F302R8) — *64 KB Flash, 16 KB SRAM*
- **Toolchain**: `arm-none-eabi-gcc`
- **Headers**: `stm32f3xx.h`, `stm32f302x8.h` (CMSIS + ST device)
- **FreeRTOS**: kernel baixado do site (pasta `FreeRTOS/` + `portable/GCC/ARM_CM4F/` + um `heap*.c`)

---

## O que o projeto faz

- Sobe **HSE=12 MHz** e configura **PLL x6 → SYSCLK=72 MHz**  
  - AHB=72 MHz, APB1=36 MHz, APB2=72 MHz  
  - FLASH: **2 wait states** + **Prefetch ON**  
  - Exporta **SYSCLK em PA8 (MCO)** para medição externa
- Configura **PA5** e **PB13** como saída
- Cria **duas tasks FreeRTOS**:
  - `vTaskBlinkPB13` → toggle a cada **100 ms**
  - `vTaskBlinkPA5` → toggle a cada **500 ms**
- **SysTick** é **configurado automaticamente pelo FreeRTOS** ao chamar `vTaskStartScheduler()`  
  (não implemente `SysTick_Handler` próprio)

---

## Trechos-chave (resumo técnico)

### Clock (RCC/FLASH)
- `HSE 12 MHz` → `PREDIV=1` → `PLLMUL=6` → **72 MHz**
- `APB1=/2` (36 MHz máx), `APB2=/1`
- `FLASH->ACR`: `LATENCY_2` + `PRFTBE`
- **MCO em PA8**: `RCC_CFGR.MCO = SYSCLK` (prescaler /1)

👉 **Importante**: defina **`HSE_VALUE=12000000UL`** no projeto, ou `SystemCoreClockUpdate()` vai calcular **48 MHz** por achar que o HSE é 8 MHz.
- Opção prática no compile: `-DHSE_VALUE=12000000UL`
- Ou ajuste em `system_stm32f3xx.c`

### FreeRTOS (port Cortex-M4F)
No `FreeRTOSConfig.h`:
```c
#define configCPU_CLOCK_HZ       ( SystemCoreClock )
#define configTICK_RATE_HZ       ( ( TickType_t ) 1000 )
#define vPortSVCHandler          SVC_Handler
#define xPortPendSVHandler       PendSV_Handler
#define xPortSysTickHandler      SysTick_Handler
```
- **Não** crie `SysTick_Handler` próprio
- Após configurar RCC, chame `SystemCoreClockUpdate()` **antes** de `vTaskStartScheduler()`

---

## Memória (SRAM 16 KB: atenção!)

- Use **apenas 1** arquivo de heap do FreeRTOS (ex.: `portable/MemMang/heap4.c`)
- Ajuste `configTOTAL_HEAP_SIZE` no `FreeRTOSConfig.h` para **6–8 KB** neste projeto (evite 16 KB)
- **Stacks** das tasks: 128 *palavras* (~512 B) é suficiente para blink
- Compile com **`-Os`** (ou `-O2`) e mantenha `-ffunction-sections -fdata-sections` + `-Wl,--gc-sections`
- Evite `printf` pesado; `--specs=nano.specs` já ajuda (não usar float no printf)

Se ver erro tipo **“region `RAM` overflowed by … bytes”**, reduza `configTOTAL_HEAP_SIZE`, verifique stacks, e confira no `.map` quem está ocupando a SRAM (procure `ucHeap`).

---

## Estrutura sugerida do repositório

```
.
├─ Inc/
│  └─ main.h
├─ Src/
│  └─ main.c
├─ FreeRTOS/
│  ├─ include/
│  ├─ portable/
│  │  └─ GCC/ARM_CM4F/
│  └─ portable/MemMang/heap4.c
├─ FreeRTOSConfig.h
├─ CMSIS/                 (headers CMSIS + device ST)
├─ Linker/
│  └─ STM32F302R8TX_FLASH.ld
├─ README.md
└─ .gitignore
```

---

## Como compilar (GCC)

- Defina includes para CMSIS, FreeRTOS `include/` e `portable/GCC/ARM_CM4F/`
- **Flags** principais:
  - `-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard`
  - `-Os -ffunction-sections -fdata-sections`
  - `-DHSE_VALUE=12000000UL`
  - `--specs=nano.specs --specs=nosys.specs`
- **Link** com o seu `.ld` (ex.: `STM32F302R8TX_FLASH.ld`)
- Garanta que **apenas um** `heap*.c` está no projeto

> Se compilar com FPU hard, **habilite a FPU no boot** (CP10/CP11 em `SCB->CPACR`) ou troque para `-mfloat-abi=softfp`.

---

## Troubleshooting

- **SystemCoreClock ficou 48 MHz** → Falta `-DHSE_VALUE=12000000UL` (ou ajuste em `system_stm32f3xx.c`)
- **RAM overflowed** → Diminua `configTOTAL_HEAP_SIZE` (6–8 KB), revise stacks e remova duplicidade de `heap*.c`
- **Handler duplicado/ausente** → confira mapeamentos `SVC/PendSV/SysTick` no `FreeRTOSConfig.h`
- **LED não pisca** → confirme pinos da sua placa (PA5=LD2 no Nucleo; PB13 pode variar), clocks de GPIO habilitados e solda/jumper

---

## Roadmap de aprendizado

1. Adicionar **UART** (registro puro) e `printf` leve para logs  
2. **Task notifications** no lugar de semáforo onde couber  
3. **TIMx** com interrupção (em NVIC, dentro da janela de syscall)  
4. **DMA** para SPI/I2C/UART, e medição com **MCO** e logic analyzer  
5. **Idle hook** para medir consumo, e **tickless idle** se fizer sentido

---

## Licenças

- Cabeçalhos ST: conforme aviso no topo dos arquivos (AS-IS / LICENSE da ST)  
- **FreeRTOS**: licença MIT (veja `license.txt` no kernel)  

---

## Referência rápida dos pinos usados

- **PA8** → **MCO** (SYSCLK /1) para medir **72 MHz** indiretamente  
- **PA5** → LED (LD2, Nucleo) — pisca a **500 ms**  
- **PB13** → LED/saída — pisca a **100 ms** (confira no seu board)

---

### Por fim
Este repositório é um **ponto de partida sólido** para quem quer dominar **STM32 + FreeRTOS** com **controle total**. Sem HAL, você enxerga exatamente como o **kernel** conversa com o **core** e como o **hardware** reage — o que se traduz em firmware **mais consciente, eficiente e portátil**.
