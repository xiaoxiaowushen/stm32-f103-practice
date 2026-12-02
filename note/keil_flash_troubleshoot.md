# Keil + ST-Link 烧录排查手册

> 参考文档（AI 整理，源自 2026-12-02 真实案例）。
> 适用环境：Keil MDK5（AC5）+ 4 针 ST-Link V2 + 自制 STM32F103VET6 电赛板。
> 归属说明：本文件是参考文档（AI 整理），放在新仓库 note/ 便于查阅；
> 它不算"本人编写"线 —— 简历和面试里只引用你自己写的代码；
> 以后用自己话重写的版本可另存一个文件名。

## 0. 最先记住的三句话

1. 报错要读**原文**，不要在脑子里翻译成自己的话。
   "烧录不进去"是你的结论；`No Algorithm found for: 08000000H - 08000577H` 才是线索。
2. 报错**最后一行越笼统越没用**（如 `Flash Download failed - "Cortex-M3"`），
   它**上面那行具体的**才是病根。
3. "旧的能烧、新的不能" = 板子/ST-Link/线/芯片都没变，唯一变量是工程文件
   → 问题一定在工程配置里，**硬件一根线都不用碰**。

## 1. 第一步：把报错归进四个箱子

| 报错关键词 | 箱子 | 排查方向 |
|---|---|---|
| `No Algorithm found for: 0800xxxx` | ① 烧录算法没登记 | Flash Download 列表 / .uvoptx |
| `No target connected` / `Cannot access target` | ② 物理链路不通 | 三根线、板子供电、H4 pin1 误接 |
| `Erase failed` / `Programming failed` / `Verify failed` | ③ 芯片或电源 | 读保护、电压跌、杜邦线太长 |
| 下载成功但程序不跑 | ④ 启动配置 | BOOT0 是否在 GND、复位电路 |

## 2. 两分钟排查单

```
1  看报错第一行，归进上面四个箱子
2  箱子①：魔术棒 → Debug → Settings → Flash Download
          列表里有 STM32F10x_512 那条吗？
          没有 → Add，一路 OK 点到底，重试
          有   → 第 3 步
3  完全关闭 Keil，用 VSCode 打开"能烧的旧工程"和"不能烧的新工程"的 .uvoptx
          比 <TargetDriverDllRegistry> 里的 <SetRegEntry>
          新的缺 ST-LINKIII-KEIL_SWO 那条 → 整条抄过去（器件 token 换成自己的）
4  箱子②：查 GND / SWCLK / SWDIO 三根线；板子 Type-C 有没有供电；
          H4 第 1 针（VCC+5V）有没有误接 ST-Link 的电源
5  还不行 → Build Output 最后五行原文贴给 AI / 发帖，不要自己猜
```

第 5 条不是放弃，是纪律：连猜三次错三次的代价已经付过了。

## 3. 案例记录（2026-12-02，新工程 01_led_gpio）

- 现象：Build 正常，Download 报
  `No Algorithm found for: 08000000H - 08000577H` / `Erase skipped!` /
  `Error: Flash Download failed - "Cortex-M3"`；同一块板旧工程能烧。
- 走过的弯路：先怀疑硬件；又在 Keil 界面里 Add 算法，没生效。
- 根因：新工程 `led.uvoptx` 的 `<TargetDriverDllRegistry>` 里只有 `UL2CM3` 一条
  `<SetRegEntry>`，**缺 `ST-LINKIII-KEIL_SWO` 那条** ——
  烧录算法（FLM）是**按调试器 key 登记**的，ST-Link 下载时查自己的 key，查不到 = 算法表空。
- 界面 Add 没生效的原因：Keil 只在**退出时**把内存里的配置写回 .uvoptx，
  界面操作没落盘就被覆盖。
- 修复：Keil 完全关闭后，手改 .uvoptx，在 UL2CM3 条目前插入一条
  `ST-LINKIII-KEIL_SWO` 的 SetRegEntry（从旧工程 DMA.uvoptx 抄，
  器件 token 由 STM32F103RC 换成 STM32F103VE）。
- 验证：`Erase Done. / Programming Done. / Verify OK.`

## 4. .uvoptx 迷你结构

```
<TargetDriverDllRegistry>
  <SetRegEntry>            ← 一条 = 一个调试器的烧录算法登记
    <Number>0</Number>
    <Key>ST-LINKIII-KEIL_SWO</Key>   ← ST-Link
    <Name>... -FF0STM32F10x_512.FLM -FS08000000 -FL080000 ...</Name>
  </SetRegEntry>                       ↑算法文件   ↑起始地址    ↑长度(512KB)
  <SetRegEntry>
    <Key>UL2CM3</Key>                  ← Keil 默认/通用下载条目
    ...
  </SetRegEntry>
</TargetDriverDllRegistry>
```

- 常见 key：`ST-LINKIII-KEIL_SWO`（ST-Link）、`JL2CM3`（J-Link）、`UL2CM3`（默认）。
- 手改铁律：**必须 Keil 完全关闭时改**；Keil 开着改 = 退出时被覆盖，白改。
- 日常修改工程配置只走 Keil 界面（魔术棒各标签）；VSCode 只用来"看"和应急。

## 5. 预防：新建工程的固定动作

```
① 建好工程先查：魔术棒 → Debug → Settings → Flash Download
   列表里有没有 STM32F10x_512；没有就 Add 一路 OK
② 先烧一个空 main（只有 while(1){}）验证下载通道是通的
③ 通道通了再开始写代码        ← 先通后写，顺序别反
```

## 6. 板级提醒（自制电赛板）

- H4（SWD）只接三根：GND=pin4、SWCLK=pin3、SWDIO=pin2；
  **pin1 = VCC+5V，绝不接 ST-Link 的电源输出**。
- BOOT0 永久接 GND（H1 的 3-5 跳线）；只有用 FlyMcu 串口烧录时才临时接 3.3V。
- printf 走左边 USART 口（CH340C）；ST-Link 不传 printf（H4 没引 SWO）。
- 烧录走 SWD 不经过片内 Bootloader，所以日常烧录与 BOOT0 无关，
  但 BOOT0 悬空会导致"下载成功却不跑"（箱子④）。

## 7. 相关文件

- 本案工程（已修好）：`D:\stm32_practice\01_led_gpio\USER\led.uvoptx`
- 登记条目来源（参考）：`D:\Old_stm32_practice\10_dma_usart_tx\USER\DMA.uvoptx`
- 烧录算法文件：Keil pack `Keil.STM32F1xx_DFP` 里的 `STM32F10x_512.FLM`
  （地址 0x08000000 起 512KB，对应 VET6）
