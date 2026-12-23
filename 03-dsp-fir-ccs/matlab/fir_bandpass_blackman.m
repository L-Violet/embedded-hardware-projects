%% Blackman 窗 FIR 带通滤波器设计
% 数字信号处理 B 课程实验（2025-12）
% 指标：fs = 1000 Hz，通带 150–350 Hz，下阻带 ≤ 100 Hz，上阻带 ≥ 400 Hz
%      （过渡带 50 Hz，要求阻带衰减 ≥ 65 dB、通带纹波 ≤ 0.05 dB）
clear; clc; close all;

%% 参数设置
fp1 = 150;   % 通带下限 Hz
fp2 = 350;   % 通带上限 Hz
fs1 = 100;   % 阻带下限 Hz
fs2 = 400;   % 阻带上限 Hz
fs  = 1000;  % 采样率 Hz

%% 归一化角频率（×π rad/sample）
wp1 = fp1 / (fs/2);
wp2 = fp2 / (fs/2);
ws1 = fs1 / (fs/2);
ws2 = fs2 / (fs/2);

%% 过渡带宽（取较窄的一侧）
delta_w = min(wp1 - ws1, ws2 - wp2);   % 这里都是 0.1π

%% Blackman 窗长度估算（经验公式 N ≈ 12π / Δω）
N = ceil(12*pi / delta_w);
N = N + mod(N+1, 2);                    % 保证奇数长度 → N = 377

%% 理想带通滤波器的截止频率（取通带 / 阻带中点）
wc1 = (ws1 + wp1)/2;
wc2 = (ws2 + wp2)/2;

%% 设计滤波器
win = blackman(N);
b   = fir1(N-1, [wc1 wc2], win);
n   = 0:N-1;

%% 绘制结果
[db, mag, pha, ~, w] = freqz_m(b, 1);
figure('Color', 'w');
subplot(2,2,1); stem(n, b, 'filled');
title('滤波器冲激响应 h[n]'); xlabel('n'); ylabel('幅度'); grid on;
subplot(2,2,2); stem(n, win, 'filled');
title('Blackman 窗函数 w[n]'); xlabel('n'); ylabel('幅度'); grid on;
subplot(2,2,3); plot(w/pi, db); axis([0 1 -120 5]);
title('幅度响应 (dB)'); xlabel('归一化频率 (\times\pi rad/sample)'); ylabel('幅度 (dB)'); grid on;
subplot(2,2,4); plot(w/pi, pha);
title('相位响应'); xlabel('归一化频率 (\times\pi rad/sample)'); ylabel('相位 (rad)'); grid on;
sgtitle('电信2304班 张恒轩 - Blackman 窗带通滤波器设计', 'FontSize', 14);

%% 频率响应计算函数
function [db, mag, pha, grd, w] = freqz_m(b, a)
    [H, w] = freqz(b, a, 1000, 'whole');
    H = H(1:501);
    w = w(1:501);               % 只取 0 ~ π
    mag = abs(H);
    db  = 20*log10(mag + eps);
    pha = angle(H);
    grd = grpdelay(b, a, w);
end
