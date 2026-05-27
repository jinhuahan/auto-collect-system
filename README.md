# STM32F103ZET6 Device Control System

本项目是将原本基于 **Jetson 开发板 + Python** 的设备控制程序迁移到 **STM32F103ZET6 + Keil MDK + STM32CubeMX HAL** 平台上的嵌入式控制工程。

系统主要用于控制：

- 4 路电磁阀
- 2 路液位传感器
- 1 个压力传感器
- 2 个蠕动泵驱动器
- 压力超限应急保护逻辑

---

## 1. 项目功能

本工程实现以下功能：

```text
1. GPIO 控制继电器，从而控制 4 个电磁阀开关
2. GPIO 读取 2 个液位传感器状态
3. USART1 + RS485 读取压力传感器数据
4. USART2 + RS485 控制两个蠕动泵驱动器
5. 压力超过设定阈值后，自动停止蠕动泵并关闭全部电磁阀
6. 支持后续扩展流程控制模块 process.c / process.h
