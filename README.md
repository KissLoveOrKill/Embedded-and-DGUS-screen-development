# XII-IOT 开发板演示项目 (xll_demo)

本项目基于 GD32F4xx 系列微控制器，专为 **XII-IOT 开发板** 设计。包含了完整的固件库支持、板级驱动（BSP）、4G 通信模块驱动以及一系列功能演示工程。

## 📂 目录结构说明

```
xll_demo/
├── GD32F4x_Firmware_Library/       # GD32F4xx 官方固件库及核心驱动
│   ├── CMSIS/                      # Cortex-M4 内核接口文件
│   ├── GD32F4xx_standard_peripheral/ # GD32F4xx 标准外设库源码与头文件
│   ├── GD32F4xx_usb_driver/        # USB 驱动库
│   ├── COPY_TO_USER/               # 用户应用层模板 (main.c, systick, 中断处理)
│   └── XLL_4G/                     # 4G 模块驱动及协议栈 (SIM7600CE, JSON, CRC, USART)
│
└── Xll-IOT_Demo_Suites/            # 演示工程套件
    ├── Utilities/                  # 开发板板级支持包 (LED, KEY, 蜂鸣器等驱动)
    └── Projects/                   # 具体演示项目文件夹
```

## 🛠 硬件资源 (XII-IOT Board)

本项目针对 **XII-IOT** 硬件平台开发，板载资源支持包括：

- **MCU**: GD32F4xx (ARM Cortex-M4)
- **人机交互**:
  - 8个 用户 LED (LED1 - LED8)
  - 8个 用户按键 (USER1 - USER8)
  - DIP 开关
  - OLED 显示接口 (部分例程支持)
- **控制与执行**:
  - 继电器控制
  - 蜂鸣器控制
  - 电机控制接口
- **通信**:
  - 4G 模块接口 (支持 SIM7600CE/SIM900 等)
  - USB 接口

## 🚀 示例工程列表

位于 `xll_demo/Xll-IOT_Demo_Suites/Projects/` 目录下，包含以下功能演示：

| 工程目录 | 功能描述 |
| :--- | :--- |
| **02_GPIO_Runing_LED-demo** | GPIO 基础控制，流水灯演示 |
| **03_EEPROM_OLED** | I2C/SPI 通信演示，EEPROM 数据读写及 OLED 屏幕显示 |
| **04_Timer_ADC_DAC_矩阵LED** | 定时器使用、ADC模数转换、DAC数模转换及矩阵LED驱动 |
| **08_PWM_motor** | PWM 波形输出，电机速度控制演示 |
| **智慧农业模板** | 综合应用案例，集成传感器采集与执行器控制，模拟智慧农业场景 |
| **01** | (基础模板/待定) |

## 📡 4G 模块与网络功能

项目集成了对 4G 模块（如 SIM7600CE）的支持，主要功能代码位于 `xll_demo/GD32F4x_Firmware_Library/XLL_4G/`。

- **核心功能**:
  - AT 指令发送与解析 (`sim7600ce.c`)
  - TCP/IP 网络连接管理
  - JSON 数据格式封装 (`message_json.c`, `cJSON`)
  - 数据校验 (`checksum.h`, `crc16.c`)

- **配置**:
  - 如果需要修改连接的服务器地址，请查找 `main.c` 或 `sim7600ce.c` 中的 `TCP_Server_IP` 和 `TCP_Server_COM` 定义。

## 💻 使用说明

1. **环境准备**: 建议使用 Keil MDK 或支持 GD32 的 IDE 进行开发。
2. **导入工程**: 进入具体的 `xll_demo/Xll-IOT_Demo_Suites/Projects` 子目录打开工程文件。
3. **编译烧录**: 编译项目并通过 J-Link / ST-Link 或 GD-Link 下载至开发板。
4. **调试**: 使用串口调试助手连接板载串口，查看运行日志（波特率通常为 115200）。

## 📝 备注

- `xll_demo/Xll-IOT_Demo_Suites/Utilities/gd32f4xx_XII-IOT.c/.h` 文件定义了开发板特定的 GPIO 映射，移植代码到其他硬件平台时需注意修改此处。
- 4G 模块初始化及状态检查代码通常位于 `main` 函数初始化阶段。

