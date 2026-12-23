# embedded-hardware-projects

电子信息工程本科课程项目代码归档 · 张恒轩（武汉理工大学，2027 届）

本仓库整理了本科阶段三个硬件 / 嵌入式方向的课程项目源码与说明文档，便于对照课程设计报告查阅。
另外在 `extras/` 中附上两份其他课程的大作业代码。

## 目录

| # | 项目 | 技术栈 | 目录 |
|---|------|--------|------|
| 1 | 基于 STM32F103 的四轴飞行器飞控系统 | STM32F103 · C（标准外设库）· Keil · Proteus | [`01-stm32f103-quadcopter`](01-stm32f103-quadcopter) |
| 2 | 48 位电话号码无缝滚动显示系统 | VHDL · Vivado 2018.3 · Xilinx Artix-7（EGO1） | [`02-fpga-48bit-scroll`](02-fpga-48bit-scroll) |
| 3 | FIR 滤波器设计与 CCS 定点 DSP 实现 | MATLAB · CCS · 定点 C | [`03-dsp-fir-ccs`](03-dsp-fir-ccs) |
| + | K-Means Streamlit 可视化 | Python · Streamlit · scikit-learn | [`extras/kmeans-streamlit`](extras/kmeans-streamlit) |
| + | 电影推荐（PySpark ALS） | PySpark · ALS · MovieLens | [`extras/movie-recommend-als`](extras/movie-recommend-als) |

## 项目一：基于 STM32F103 的四轴飞行器飞控系统

课程设计（2026.06 – 2026.07），在 Keil + Proteus 环境下完成软件设计与仿真。

- **PWM 调速**：TIM2（CH2/CH3/CH4）+ TIM3（CH1）输出四路硬件 PWM，
  `TIM_Prescaler = 71`、`TIM_Period = 999` → 72 MHz / 72 / 1000 = **1 kHz**；PWM1 模式、向上计数。
- **五种姿态的差速控制**（比较值）：

  | 姿态 | 左前 TIM2_CH2 | 右前 TIM2_CH3 | 左后 TIM2_CH4 | 右后 TIM3_CH1 |
  |------|:---:|:---:|:---:|:---:|
  | 停机 | 0 | 0 | 0 | 0 |
  | 上升 | 800 | 800 | 800 | 800 |
  | 下降 | 300 | 300 | 300 | 300 |
  | 左转 | 400 | 750 | 400 | 750 |
  | 右转 | 750 | 400 | 750 | 400 |

- **串口中断**：USART1（PA9/PA10）9600 bps、8N1，开启 `USART_IT_RXNE` 接收中断；中断内把单字节控制码写入全局缓冲并置标志，主循环非阻塞解析后立即改写比较寄存器。SSCOM 以 100 ms 间隔循环发码测试无丢包，指令到动作响应 **≤ 100 ms**（任务指标 ≤ 1 s）。
- **外设**：TIM1 输入捕获读 HC-SR04 测距、软件模拟 I²C 读 PCF8591、四路红外循迹、SG90 舵机、LCD1604 状态显示；手动遥控 / 自动循迹避障双模式。
- **已知不足与改进方向**：开环运行，无姿态反馈、无数字滤波；提出加装 MPU6050 并引入 PID 闭环的方案。

### 文件

```
01-stm32f103-quadcopter/
├── README.md
└── src/
    ├── fmotor.c   # PWM 驱动与五种姿态的差速控制（fly_run_sta）
    ├── usart.c    # USART1 初始化 + 接收中断
    └── main.c     # 主循环：指令解析 → 调用 fly_run_sta
```

> 说明：代码按课程设计报告原文整理，未做二次编译。报告里存在少量命名前后不一致
> （如 `usart_init()` 与 `main.c` 中的 `USART1_Init()`、`USART1_RX_BUF` 的数组写法、
> `drone_dir` 的动作码 3~7 与 `fly_run_sta` 的 case 0~4 的对应关系），上板前需统一；
> 头文件 `fmotor.h / usart.h / system.h` 未附在报告中，未包含在本仓库。

## 项目二：48 位电话号码无缝滚动显示系统

《FPGA 技术应用》综合实验（2025.11），正点原子 EGO1 开发板（Xilinx Artix-7），Vivado 2018.3 + VHDL。

- **无缝循环滚动**：48 bit 电话号码寄存器 `phone(47 downto 0)`，每个滚动节拍循环移位一位，
  `phone <= phone(43 downto 0) & phone(47 downto 44)`（向右）或反向（向左），首尾自动衔接。
- **三套时基**（100 MHz 系统时钟，`P17`）：
  - 500 Hz 动态扫描：`SCAN_MAX = 199_999`（200 000 个周期 = 2 ms）
  - ≈1 Hz 滚动：每 500 个扫描节拍（`ROLL_MAX = 500`）移位一次
  - 20 ms 按键消抖：`XD_MAX = 1_999_999`（2 000 000 个周期）
- **显示**：8 位共阴数码管动态扫描（3 bit 位选自动回绕 + 8 选 1 段码多路选择 + 七段译码）；
  同一组段码同时驱动 `seg_data0` 与 `seg_data1`（**双段选并联**），500 Hz 刷新下亮度与均匀性提升，
  实际观感较单组段选亮约 30%。
- **控制**：消抖后产生单脉冲；中心键切换滚动方向、右键暂停 / 继续、`rst` 复位恢复初值。
- **约束**：完整 XDC 管脚约束 + `create_clock -period 10.000`（100 MHz），综合、实现后上板验证。

### 文件

```
02-fpga-48bit-scroll/
├── README.md
├── rtl/roll.vhd    # entity roll + architecture Behavioral
└── constr/roll.xdc # 管脚约束 + create_clock
```

> 说明：约束文件中包含 `led[0..7]` 的管脚定义，但 `roll` 实体未声明 led 端口，上板前需删除或补充该端口；
> 报告中复位初值为 `x"157692181630"`，演示视频里显示的是另一组号码，属报告内的小出入，代码保持报告原样。

## 项目三：FIR 滤波器设计与 CCS 定点 DSP 实现

《数字信号处理 B》课程实验（2025.11 – 2025.12）。

- **设计指标**：采样率 fs = 1000 Hz，通带 150–350 Hz，下阻带 ≤100 Hz、上阻带 ≥400 Hz，
  过渡带 50 Hz；要求阻带衰减 ≥65 dB、通带纹波 ≤0.05 dB。
- **窗函数法**：Δω = 0.1π，按 Blackman 窗经验式 N ≈ 12π/Δω = 376.99 取奇数 **N = 377**；
  `fir1(N-1, [wc1 wc2], blackman(N))`，截止频率取通带 / 阻带中点。
- **结果**：通带波动 <0.02 dB；阻带衰减 >82 dB（最低约 −90 dB，比要求的 65 dB 高约 17 dB）；
  过渡带 50 Hz；h[n] 偶对称、中心 n = 188，群延迟恒为 188 个采样点（Type-I 严格线性相位）。
- **CCS 定点实现**：MATLAB 计算系数并量化语音数据（.dat）→ 导入 CCS，用定点 C 在 DSP 上做卷积 →
  导出回 MATLAB 对比时域波形与频谱：
  - 低通：通带 500 Hz / 阻带 800 Hz，阻带衰减 >40 dB
  - 高通：通带 1000 Hz / 阻带 700 Hz，阻带衰减 >35 dB
  - 汉明窗、30–50 阶，通带衰减 <3 dB；与 MATLAB 浮点结果量化误差 ≤ ±1 LSB。

### 文件

```
03-dsp-fir-ccs/
├── README.md
└── matlab/fir_bandpass_blackman.m   # Blackman 窗 FIR 带通滤波器设计 + freqz_m
```

> 说明：`fir_bandpass_blackman.m` 按报告中的程序整理并补充换行 / 缩进，逻辑未改；
> CCS 侧的定点 C 代码在报告中未附全文，故未收录。

## extras

- **`extras/kmeans-streamlit`** —— 《机器学习导论》大作业：Streamlit + scikit-learn 的 K-Means 可视化演示
  （`app.py` 44 行，含 4 个滑块、质心标记，可观察 K 与真实簇数不一致时的强制割裂），
  附 `Iris_Exp5.ipynb` 与 `requirements.txt`。
- **`extras/movie-recommend-als`** —— 《大数据技术基础》大作业：PySpark + ALS 协同过滤，
  MovieLens ml-latest-small（约 10 万条评分），RMSE ≈ 0.89。数据文件较大未上传，
  运行前需自备 `ml-latest-small/` 数据集。

## 说明

- 本仓库为**课程作业代码归档**，不是生产级项目；每个目录的 README 写明了已验证的范围与已知不足。
- 三个主项目的数据（指标、频率、误差等）均来自对应课程设计报告的实测 / 仿真结果。
- 联系方式：1103930034@qq.com
