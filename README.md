# 📈 MCU-Waveform-Meter-Hardware — 单片机波形参数测量仪（代码 + 原理图/PCB + 仿真）

> 📂 **所属分类**：`【分类一：嵌入式固件与硬件电路】` · [⬅️ 返回作品集总导览目录](https://github.com/WorldPeace2026)

**一句话说明白这是啥**：一套完整的“从画电路板到写单片机代码”的小型电信号测量仪工程。它能采集外部输入的模拟电压波形，实时算出波形的**峰峰值、平均值、有效值（RMS）和波形因数**并在液晶屏上显示出来。

---

## 💡 为什么要做这个项目 & 我在里面的角色与作用

- **我的角色**：**独立完成软硬件全流程**（包含元器件选型、原理图与 PCB 绘制、BOM 物料清单整理、Proteus 电路仿真以及单片机采样计算代码编写）。
- **解决了什么麻烦（我起到的核心作用）**：
  1. **在低配单片机上算准小数，还不卡顿**：51 单片机没有硬件浮点运算单元，直接算小数和开方又慢又占内存。我用“整数放大定点数”的办法（先把采样电压按比例放大成毫伏级整数再做累加、平方和与开方），省掉了昂贵的浮点开销，刷新又快又准。
  2. **打通了两种主流硬件设计工具**：同时整理了 **Altium Designer** 和 **立创 EDA** 两套完整的原理图、PCB 板图和元器件采购清单（BOM），方便直接打样制板。
  3. **没板子也能在电脑上直接跑通验证**：配套搭好了 Proteus 硬件仿真电路图，在电脑上加载代码就能直接看信号输入和屏幕读数效果。

---

## 📂 目录里都有啥

```text
├── firmware/             # 单片机 C 语言采样与波形参数计算源码及 Keil 工程
├── hardware-altium/      # Altium Designer 原理图 (.SchDoc) 与 PCB 工程 (.PrjPcb / .PCBDOC)
├── hardware-easyeda/     # 立创 EDA 原理图、PCB 设计文件与元器件 BOM 清单 (.csv)
└── simulation-proteus/   # Proteus 电路联合仿真文件 (.pdsprj)
```

---

## 🚀 怎么查看与运行

- **看代码 / 编译**：用 Keil C51 打开 `firmware/BOBO.uvproj` 编译源码。
- **看仿真效果**：用 Proteus 8 打开 `simulation-proteus/BOBO.pdsprj` 运行仿真。
- **看硬件板图**：用 Altium Designer 打开 `hardware-altium/WaveMeasure.PrjPcb`，或在立创 EDA 中导入 `hardware-easyeda/` 下的工程文件。
