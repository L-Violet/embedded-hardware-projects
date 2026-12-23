#include "system.h"
#include "usart.h"
#include "fmotor.h"
// 定义系统状态控制变量
u8 drone_dir = 0; // 飞行动作码：1前进，2后退，3左转，4右转，5上升，6下降，7停机
int main(void)
{
// 1. 系统核心时钟与中断分组初始化
NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  // 中断优先级分组设为2组
RCC_SYSCLKConfig(RCC_SYSCLKSource_HSI);          // 配置内部高速时钟作为系统时钟源
// 2. 核心底层硬件外设初始化 (仅保留飞行驱动与通信必备模块)
fmotor_init();       // 初始化四轴电机硬件PWM驱动端口及定时器TIM2/TIM3
USART1_Init(9600);   // 初始化串口1并开启接收中断，波特率设定为9600
// 3. 上电初始状态设定
drone_dir = 0;           // 系统默认状态初始化为停机
fly_run_sta(drone_dir);  // 强制电机输出占空比为0，确保上电安全
// 4. 进入飞控核心业务主循环
while(1)
{
if(USART1_RX_BUF[0] != 0) // 校验是否接收到新的串口单字节指令
{
// 匹配上位机控制码，更新飞行动作状态
switch(USART1_RX_BUF[0])
{
case LEFT_CMD:  drone_dir = 3; break; // 解析为左转指令
case RIGHT_CMD: drone_dir = 4; break; // 解析为右转指令
case UP_CMD:    drone_dir = 5; break; // 解析为上升指令
case DOWN_CMD:  drone_dir = 6; break; // 解析为下降指令
case STOP_CMD:  drone_dir = 7; break; // 解析为停机指令
default: break;
}
// 动作码解析完毕，清除接收缓冲区，释放接收锁以等待下一次指令
USART1_RX_BUF[0] = 0;
// 立即调用底层封装函数，更新定时器PWM比较寄存器，执行对应的飞行姿态
fly_run_sta(drone_dir);
}
}
}
