#include "fmotor.h"
// 初始化四轴电机硬件PWM驱动端口及定时器配置
void fmotor_init(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
TIM_OCInitTypeDef TIM_OCInitStructure;
// 开启GPIOA外设端口时钟以及定时器TIM2、TIM3的总线时钟
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 | RCC_APB1Periph_TIM3, ENABLE);
// 配置TIM2通道2、3、4对应的PA1、PA2、PA3引脚为复用推挽输出
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_Init(GPIOA, &GPIO_InitStructure);
// 配置TIM3通道1对应的PA6引脚为复用推挽输出
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
GPIO_Init(GPIOA, &GPIO_InitStructure);
// 定时器基础时基配置：设置自动重装值与时钟预分频系数
TIM_TimeBaseStructure.TIM_Period = 999;        // 自动重装载值设定为999
TIM_TimeBaseStructure.TIM_Prescaler = 71;       // 预分频系数设定为71，实现标准控制频率
TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // 向上计数模式
TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
// 配置定时器为硬件PWM1输出模式，并使能输出通道
TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; // 高电平有效
// 逐一初始化四路电机对应的定时器输出比较通道
TIM_OC2Init(TIM2, &TIM_OCInitStructure); // 电机1通道
TIM_OC3Init(TIM2, &TIM_OCInitStructure); // 电机2通道
TIM_OC4Init(TIM2, &TIM_OCInitStructure); // 电机3通道
TIM_OC1Init(TIM3, &TIM_OCInitStructure); // 电机4通道
// 使能各输出通道的捕获比较预装载寄存器
TIM_OC2PreloadConfig(TIM2, TIM_ICPreload_Enable);
TIM_OC3PreloadConfig(TIM2, TIM_ICPreload_Enable);
TIM_OC4PreloadConfig(TIM2, TIM_ICPreload_Enable);
TIM_OC1PreloadConfig(TIM3, TIM_ICPreload_Enable);
// 启动定时器2与定时器3硬件计数器，正式输出驱动波形
TIM_Cmd(TIM2, ENABLE);
TIM_Cmd(TIM3, ENABLE);
}
// 根据动作控制码统一重写四路电机占空比，实现差速姿态控制
void fly_run_sta(uint8_t sta)
{
switch(sta)
{
case 0: // 停机姿态：四路电机比较寄存器清零，无人机静止
TIM_SetCompare2(TIM2, 0);
TIM_SetCompare3(TIM2, 0);
TIM_SetCompare4(TIM2, 0);
TIM_SetCompare1(TIM3, 0);
break;
case 1: // 上升姿态：四路电机PWM占空比同步增大，提供向上爬升动力
TIM_SetCompare2(TIM2, 800);
TIM_SetCompare3(TIM2, 800);
TIM_SetCompare4(TIM2, 800);
TIM_SetCompare1(TIM3, 800);
break;
case 2: // 下降姿态：四路电机PWM占空比同步减小，实现平稳垂直缓降
TIM_SetCompare2(TIM2, 300);
TIM_SetCompare3(TIM2, 300);
TIM_SetCompare4(TIM2, 300);
TIM_SetCompare1(TIM3, 300);
break;
case 3: // 左转姿态：加大右侧电机动力，调小左侧电机动力，产生左偏航力矩
TIM_SetCompare2(TIM2, 400); // 左前电机低速
TIM_SetCompare3(TIM2, 750); // 右前电机高速
TIM_SetCompare4(TIM2, 400); // 左后电机低速
TIM_SetCompare1(TIM3, 750); // 右后电机高速
break;
case 4: // 右转姿态：加大左侧电机动力，调小右侧电机动力，产生右偏航力矩
TIM_SetCompare2(TIM2, 750); // 左前电机高速
TIM_SetCompare3(TIM2, 400); // 右前电机低速
TIM_SetCompare4(TIM2, 750); // 左后电机高速
TIM_SetCompare1(TIM3, 400); // 右后电机低速
break;
default:
break;
}
}
