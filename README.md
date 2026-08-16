<div align="center">

# 🚗 双模式智能小车（循迹 + 避障）

[![MCU](https://img.shields.io/badge/MCU-STC89C52-blue.svg)]()
[![Language](https://img.shields.io/badge/Language-C-00599C.svg?logo=c&logoColor=white)]()
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![GitHub stars](https://img.shields.io/github/stars/hug-creator/stc89c52-smart-car.svg?style=social)]()
[![Last commit](https://img.shields.io/github/last-commit/hug-creator/stc89c52-smart-car.svg)]()

基于 **STC89C52（51 单片机）** 的双模式智能小车，支持**循迹行驶**与**红外避障**，按键一键切换。<br/>
全部代码**寄存器级裸机实现**，软件 PWM 由定时器中断生成，不依赖任何库。

</div>

---

## ✨ 功能特性

- 🏎️ **软件 PWM 调速**：定时器 0 中断实现两路软件 PWM（100Hz、1% 分辨率），左右轮差速控制
- 🧭 **循迹行驶**：YL-70 四路红外传感器，状态判定 + 差速转向（直线 / 左右转 / 原地转 / 丢线停车）
- 🚧 **红外避障**：YL-70 红外避障模块，检测前方障碍物方向并自动转向
- 🔀 **模式切换**：按键切换循迹 / 避障模式，LED 指示当前状态

## 🧰 硬件清单

| 器件 | 型号 / 规格 | 数量 |
|------|------------|------|
| 主控 | STC89C52 最小系统板（12MHz 晶振） | 1 |
| 电机 | 直流减速电机（1:48 或 1:120） | 2 |
| 电机驱动 | L298N | 1 |
| 循迹传感器 | YL-70 四路循迹模块 | 1 |
| 避障传感器 | YL-70 红外避障模块 | 2 |
| 按键 / LED | 轻触按键、发光二极管 | 各 1 |
| 电源 | 18650 电池组 / 7.4V 锂电池 | 1 |

## 🔌 接线图

![接线图](docs/wiring.svg)

## 🏗️ 软件架构

![软件架构](docs/architecture.svg)

## 📦 目录结构

```
smart-car/
├── main.c              # 主程序 + 模式切换 + 控制逻辑
├── motor.h / motor.c   # 电机方向 + 软件 PWM（定时器 0）
├── tracking.h / .c     # 四路循迹传感器
├── avoid.h / avoid.c   # 红外避障传感器
├── docs/
│   ├── wiring.svg      # 接线图
│   └── architecture.svg
└── README.md
```

## ⚙️ 核心原理：软件 PWM

STC89C52 无硬件 PWM，本项目用定时器 0 中断实现：

1. 定时器 0 每 **100μs** 进一次中断（12MHz 晶振下 1 机器周期 = 1μs）
2. 一个 PWM 周期 = 100 次中断 = **10ms**（100Hz）
3. 占空比 0~100，分辨率 1%
4. 中断里比较当前节拍与目标占空比，控制 ENA/ENB 引脚电平

## 🚀 编译与烧录（Keil C51）

1. 新建 Keil uVision 工程，器件选择 **Atmel AT89C52**（或 STC89C52）
2. 加入 `main.c`、`motor.c`、`tracking.c`、`avoid.c`
3. 编译生成 `.hex`，用 STC-ISP 软件 + USB 转 TTL 烧录

## 🎬 演示

> 📷 在此处添加演示图片 / GIF（建议上传到仓库 `docs/demo.gif`，然后引用）：
>
> ```markdown
> ![演示](docs/demo.gif)
> ```

## 🧭 二次开发

- 调整 `main.c` 中 `BASE_SPEED`（基础速度）、`TURN_DIFF`（转向差速）、`AVOID_SPEED`（避障速度）
- 循迹逻辑在 `track_run()`，避障逻辑在 `avoid_run()`，均可独立修改
- 循迹判定优先级见 `tracking.c` 顶部注释

## 📝 更新日志

- **2026-08-16**：避障正前方障碍改为先后退再转向，避免左右都有障碍时原地打转
- **2026-08-14**：美化 README（徽章、接线图、架构图、MIT 许可证）
- **2026-08-14**：初版发布

## 📄 License

[MIT](LICENSE) © hug-creator
