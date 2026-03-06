# minirvEMU_VGA: 简易 RISC-V 处理器模拟器

本项目在简易 RISC-V 处理器模拟器（minirvEMU）的基础上扩展了对 VGA 图像输出的支持。通过引入内存映射 I/O (MMIO) 机制，仅依靠 8 条基础指令即可完成复杂图像（如“一生一芯”图案）的绘制。此外，项目包含了基础的屏幕测试程序以及用于验证处理器逻辑的 C 程序二进制测试文件。

## 1. 项目目录结构

```text
.
├── logisim-bin               # 测试数据文件夹
│   ├── mem.bin / mem.hex / mem.txt
│   ├── sum.bin / sum.hex / sum.txt
│   └── vga.txt
├── minirvEMU_v3              # 核心模拟器，支持 VGA 显存映射
│   ├── build/
│   ├── Makefile
│   ├── minirvEMU_v3.c
│   ├── vga.bin / vga.hex
├── screensaver               # 基础测试一：显示简单的蓝色图片
│   ├── build/
│   ├── Makefile
│   └── screensaver.c
└── screensaver2              # 基础测试二：显示渐变颜色图案
    ├── build/
    ├── Makefile
    └── screensaver2.c
```


## 2. 核心指令集 (共 8 条)

本模拟器完整实现了以下 8 条基础 RISC-V 指令：

* **add**: 寄存器加法。
* **addi**: 立即数加法（包含符号扩展逻辑）。
* **lui**: 加载高位立即数。
* **jalr**: 间接跳转并链接寄存器。
* **lw**: 读取字（32位），假设访存地址对齐（最低 2 位为 0）。
* **lbu**: 读取无符号字节，根据地址偏移截取对应字节并进行零扩展。
* **sw**: 写入字（32位）。
* **sb**: 写入字节，通过字节写使能掩码控制特定字节的写入。

## 3. VGA 显存映射 (MMIO) 实现机制

模拟器在 C 代码中额外定义了一个专用的像素数组作为虚拟帧缓冲区（Frame Buffer），并对写入操作进行拦截处理：

* **写指令 (sw) 拦截**：硬件将显存地址空间映射到 `[0x20000000, 0x20040000)`。在模拟 `sw` 指令时，模拟器会检查目标地址 `addr`。
  * 若地址落在该区间，说明程序试图在屏幕画点，模拟器会将该次写入操作记录到上述定义的像素数组中。
  * 若不在该区间，则执行常规的内存写入。
* **延迟刷新机制**：出于性能考虑，每次 `sw` 并不直接刷新屏幕。程序运行结束后，模拟器通过 AM (Abstract-Machine) 提供的 API，将像素数组中的数据一次性显示到物理屏幕上。

## 4. 处理器逻辑验证与测试标准

使用 `logisim-bin` 中的 `mem.bin` 和 `sum.bin` 测试处理器的执行正确性：

* **执行周期**：两个程序的预期运行时间均为 6000 个周期。
* **结束状态检查**：运行 6000 周期后陷入死循环，此时 PC 值应位于 `halt` 函数附近（对比反汇编 `.txt` 文件确认），且寄存器 `a0` 的值必须为 0。

## 5. 数据转换脚本 (Hex to Bin)

如果需要将 `.hex` 文本转换为模拟器可直接读取的 `.bin` 二进制文件，请使用以下转换命令（以 `sum.hex` 为例）：

```bash
tail -n +2 logisim-bin/sum.hex | sed -e 's/.*: //' -e 's/ /\n/g' | sed -e 's/\(..\)\(..\)\(..\)\(..\)/\4 \3 \2 \1/' | xxd -r -p > logisim-bin/sum.bin
```

## 6. 编译与运行

本项目基于 Abstract-Machine (AM) 框架构建。进入对应目录后通过 `make run` 执行：

```bash
# 运行纯蓝屏测试
cd screensaver
make ARCH=native run

# 运行渐变色测试
cd ../screensaver2
make ARCH=native run

# 运行 RISC-V VGA 模拟器（显示一生一芯图案）
cd ../minirvEMU_v3
make ARCH=native run
