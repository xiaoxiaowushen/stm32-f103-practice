# STM32 实验工程搭建标准流程

适用环境：**STM32F103VET6 + Keil µVision 5 + STM32 Standard Peripheral Library（SPL）V3.5.0**。

这份流程用于每次从头建立一个独立实验工程。示例以 `TIM2_Study` 为例，实际使用时把实验名替换成自己的名称。

## 1. 固定工程目录结构

```text
TIM2_Study/
├── Project/
│   ├── TIM2_Study.uvprojx
│   └── TIM2_Study.uvoptx             # Keil 自动生成，可有可无
├── User/
│   ├── main.c
│   ├── stm32f10x_it.c
│   ├── stm32f10x_it.h
│   └── stm32f10x_conf.h
├── Hardware/
│   ├── LED/
│   │   ├── led.c
│   │   └── led.h
│   └── TIMER/
│       ├── timer.c
│       └── timer.h
├── Library/
│   ├── CMSIS/
│   │   ├── CoreSupport/
│   │   └── DeviceSupport/ST/STM32F10x/
│   └── STM32F10x_StdPeriph_Driver/
│       ├── inc/
│       └── src/
└── Start/
    └── startup_stm32f10x_hd.s
```

从 SPL V3.5.0 压缩包中，将 CMSIS 和 `STM32F10x_StdPeriph_Driver` 的文件按此结构整理或复制。CMSIS 子目录的实际层级以解压包内容为准；关键是能找到 CMSIS 核心头文件、`stm32f10x.h`、设备相关 CMSIS 文件，以及外设库 `inc` 和 `src`。

每个实验独立放在自己的目录中。源文件保存在 `User`、`Hardware`、`Library`、`Start` 等目录，Keil 工程文件放在 `Project` 中。

## 2. 新建工程并选择芯片

1. 在 Keil 5 中选择 **Project → New µVision Project**。
2. 将工程文件保存到实验目录的 `Project` 文件夹中，例如：
   `TIM2_Study/Project/TIM2_Study.uvprojx`。
3. 在器件列表中选择 **STMicroelectronics → STM32F103VE**（对应完整型号 STM32F103VET6）。
4. 若 Keil 询问是否添加器件启动文件，确认后检查工程中只保留一份有效的启动文件和一套系统初始化实现。

### 芯片与启动文件

STM32F103VET6 属于高密度（High-density）器件，使用高密度启动文件：

```text
startup_stm32f10x_hd.s
```

在 SPL V3.5.0 中通常位于 CMSIS 的 STM32F10x 设备支持目录下的 `startup/arm/`。将其放入工程的 `Start` 目录并加入 Keil 工程。不要同时加入其他密度等级的启动文件，也不要在芯片包已自动添加启动文件时再重复加入一份。

如果工程使用 SPL 的 `SystemInit()`，确保 CMSIS 设备支持目录中的 `system_stm32f10x.c` 也加入工程且只加入一次。不同工程模板可能已包含它；编译前检查避免重复定义。

## 3. 设置预处理宏

打开 **Options for Target → C/C++ → Define**，设置：

```text
USE_STDPERIPH_DRIVER,STM32F10X_HD
```

- `USE_STDPERIPH_DRIVER`：启用 SPL 外设库配置入口。
- `STM32F10X_HD`：声明目标为 STM32F10x 高密度器件。

确认 `stm32f10x_conf.h` 位于 Include Paths 可搜索的目录中。此配置头文件会按 SPL 头文件的机制包含本实验启用的外设头文件。

## 4. 设置 Include Paths（以 `.uvprojx` 所在目录为基准）

打开 **Options for Target → C/C++ → Include Paths**。Keil 对工程中的相对 Include Path 按工程文件目录解析；本流程的 `.uvprojx` 位于 `Project`，因此到同级目录必须先退一级。

例如 `Project` 与 `User`、`Hardware`、`Library`、`Start` 是兄弟目录，路径应以 `..\` 开头：

```text
..\User
..\Hardware\LED
..\Hardware\TIMER
..\Library\CMSIS\CoreSupport
..\Library\CMSIS\DeviceSupport\ST\STM32F10x
..\Library\STM32F10x_StdPeriph_Driver\inc
```

对应关系示例：

| 目标目录 | 从 `Project` 出发的相对路径 |
|---|---|
| `User` | `..\User` |
| `Hardware\LED` | `..\Hardware\LED` |
| `Hardware\TIMER` | `..\Hardware\TIMER` |
| CMSIS CoreSupport | `..\Library\CMSIS\CoreSupport` |
| CMSIS STM32F10x device support | `..\Library\CMSIS\DeviceSupport\ST\STM32F10x` |
| SPL 头文件目录 | `..\Library\STM32F10x_StdPeriph_Driver\inc` |

如果你的 CMSIS 目录层级与示例不同，只需按实际目录调整对应项。Include Paths 填**存放头文件的目录**，不要填写某个 `.h` 文件的完整文件名。新增硬件模块目录时，也将它的目录加入 Include Paths。

> **路径记忆规则：** `.uvprojx` 在 `Project`，需要访问其同级的 `User`、`Hardware`、`Library` 或 `Start` 时，统一从 `..\User`、`..\Hardware...`、`..\Library...`、`..\Start...` 开始。

## 5. 建立 Keil Groups 并添加文件

Keil 左侧 Project 窗口中的 Group 只是工程内的逻辑分组。建议建立：

| Group | 放入内容 |
|---|---|
| `START` | `startup_stm32f10x_hd.s` |
| `USER` | `main.c`、`stm32f10x_it.c`，以及用户自己的配置或业务源文件 |
| `HARDWARE` | 当前实验使用的硬件模块源文件，例如 `led.c`、`timer.c` |
| `CMSIS` | `system_stm32f10x.c`（工程需要时，只加入一次） |
| `STM32F10x_StdPeriph_Driver` | 本实验实际使用到的 SPL `.c` 源文件 |

Group 名称可按个人习惯调整，重点是文件来源清楚、每个需要编译的实现文件只加入一次。

### 只添加用到的 SPL `.c` 文件

SPL 驱动实现位于：

```text
..\Library\STM32F10x_StdPeriph_Driver\src
```

只把当前实验依赖的 `.c` 文件加入 Keil 工程，不需要把 `src` 中全部文件一次性加入。常见对应关系：

| 功能/API | 通常需要的 SPL 源文件 |
|---|---|
| GPIO | `stm32f10x_gpio.c` |
| RCC 时钟控制 | `stm32f10x_rcc.c` |
| 定时器 TIM | `stm32f10x_tim.c` |
| USART | `stm32f10x_usart.c` |
| ADC | `stm32f10x_adc.c` |
| DMA | `stm32f10x_dma.c` |
| EXTI | `stm32f10x_exti.c` |
| NVIC 辅助函数（如使用 `NVIC_Init`） | `misc.c` |

例如，GPIO + TIM2 实验通常需要 `stm32f10x_gpio.c`、`stm32f10x_rcc.c`、`stm32f10x_tim.c`；如果还调用 `NVIC_Init`，再加入 `misc.c`。根据代码实际调用的外设和辅助 API 检查依赖。

### 头文件不单独编译

`.h` 头文件用于声明函数、类型、宏和配置，通过 `#include` 被 `.c` 文件引用；它们**不作为独立编译单元编译**。把头文件所在目录加到 Include Paths，并在源代码中包含，例如：

```c
#include "stm32f10x_gpio.h"
#include "led.h"
```

可以为了工程浏览方便，把 `.h` 显示在 Keil Group 中，但这只是便于查看；不要把它当成需要编译的 `.c` 文件。真正需要加入构建的是启动文件和所需的 `.c` 实现文件。

## 6. 编译前检查清单

- [ ] 目标器件为 `STM32F103VE`，对应 STM32F103VET6。
- [ ] 启动文件为 `startup_stm32f10x_hd.s`，且没有重复启动文件。
- [ ] `STM32F10X_HD` 与 `USE_STDPERIPH_DRIVER` 宏已设置。
- [ ] `.uvprojx` 位于 `Project`，所有到同级目录的 Include Paths 都从 `..\` 开始。
- [ ] Include Paths 覆盖 `User`、本实验使用的 `Hardware` 目录、CMSIS 头文件目录和 SPL `inc` 目录。
- [ ] `stm32f10x_conf.h` 能被找到，并启用了所需外设头文件。
- [ ] 只加入当前实验需要的 SPL `.c` 文件；对应头文件通过 `#include` 使用。
- [ ] `misc.c` 仅在使用相关 NVIC 辅助函数时加入。
- [ ] `system_stm32f10x.c`（若需要）与启动文件各只有一份实现。
- [ ] 用户模块的 `.c` 已加入工程，模块头文件能通过 Include Paths 找到。
- [ ] 没有重复加入同一个源文件或导致重复定义的文件。
- [ ] 执行 **Rebuild**，检查错误和警告；确认生成目标文件后再下载到开发板验证。

## 7. 每次实验的固定工作流

1. 用实验名称创建独立目录，例如 `TIM2_Study`。
2. 建立固定子目录：`Project`、`User`、`Hardware`、`Library`、`Start`。
3. 在 `Project` 中新建 Keil 工程，选择 `STM32F103VE`。
4. 添加高密度启动文件；检查 CMSIS 系统文件是否需要，并避免重复。
5. 设置 `USE_STDPERIPH_DRIVER,STM32F10X_HD`。
6. 按 `.uvprojx` 所在的 `Project` 目录填写 Include Paths；访问同级目录时使用 `..\...`。
7. 建立 Groups，加入用户源文件、硬件模块源文件、启动文件和实际需要的库 `.c` 文件。
8. 通过 `#include` 使用头文件；不要把 `.h` 当作需要编译的源文件。
9. Rebuild 并按清单检查报错；通过后再下载、运行和验证实验。
10. 新实验继续沿用目录和配置规则，只增加本实验需要的模块与依赖。

**判断文件是否要加入工程的简单方法：**它是否提供本实验需要编译的实现？需要编译的 `.c`（以及启动 `.s`）加入工程；声明接口的 `.h` 通过 Include Paths 和 `#include` 使用。
