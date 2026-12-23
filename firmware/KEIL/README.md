# Keil C51 工程说明

## 目录结构

```
KEIL/
├── BUILD.BAT              # 命令行编译脚本
├── STARTUP.A51            # 启动代码（清零IDATA/XDATA，设堆栈）
├── stc8h1k17.uvproj       # µVision 项目文件（双击打开）
├── OUTPUT/                # 编译输出目录
│   ├── main.obj
│   ├── startup.obj
│   ├── stc8h1k17.omf
│   └── stc8h1k17.hex      ← 最终固件，用 STC-ISP 下载
```

## 两种使用方法

### 方法一：µVision IDE（推荐）

1. 安装 Keil C51 (PK51)，建议 Keil v5 以上
2. 安装 STC 设备数据库（运行 STC-ISP → Keil仿真设置 → 添加型号与头文件）
3. 双击 `stc8h1k17.uvproj` 打开项目
4. 点击 **Project → Rebuild all target files** (或按 F7)
5. 输出 HEX 文件在 `OUTPUT/` 目录

> 如果 µVision 提示找不到 STC8H1K17 设备，可在 Target Options → Device 中
> 手动选择 "STC MCU" 或通用 8051，不影响编译。

### 方法二：命令行编译

1. 确保 Keil C51 已安装，`C51.EXE` / `A51.EXE` / `L51.EXE` / `OH51.EXE` 在 PATH 中
2. 打开命令行，进入 `KEIL` 目录
3. 运行：`BUILD.BAT`
4. 输出 HEX 文件在 `OUTPUT\stc8h1k17.hex`

> 如果 Keil 装在其他路径，先编辑 `BUILD.BAT` 中的 `KEIL` 变量。

## 头文件说明

- `..\include\stc8h.h` — STC8H1K17 SFR 头文件（Keil C51 版）
- `..\include\config.h` — 项目配置（不变）

## 芯片资源分配

| 资源 | 说明 |
|------|------|
| Flash | 17KB，当前固件 < 2KB |
| IRAM | 256B，堆栈 32B，变量约 80B |
| XRAM | 1024B，滤波缓冲 + 串口缓冲约 200B |
| 定时器0 | 10ms 周期中断 |
| **定时器2** | **软件UART 9600bps 接收 (3x过采样)** |
| UART1 | 未使用 (P3.0/P3.1悬空) |
| 软件UART | P3.4(RX)/P3.5(TX) 接收雷达数据 |
| 软件串口 | P1.7 发送115200bps给车机 |

## 烧录

用 STC-ISP 软件下载 `OUTPUT\stc8h1k17.hex`：
- 芯片型号选择 **STC8H1K17**
- 内部 IRC 频率选择 **35 MHz**
- 下载时按 P3.2 接地进入下载模式（或冷启动）
