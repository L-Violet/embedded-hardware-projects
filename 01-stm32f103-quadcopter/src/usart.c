#include "usart.h"
// 定义全局单字节串口接收缓冲区与数据就绪标志位
uint8_t USART1_RX_BUF = 0;
uint8_t USART1_RX_FLAG = 0;
// 初始化串口1外设，配置通信速率并绑定内核中断
void usart_init(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
USART_InitTypeDef USART_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;
// 使能USART1硬件外设时钟以及GPIOA端口时钟
RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);
// 配置串口发送引脚PA9为复用推挽输出模式
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_Init(GPIOA, &GPIO_InitStructure);
// 配置串口接收引脚PA10为浮空输入模式
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
GPIO_Init(GPIOA, &GPIO_InitStructure);
// 串口核心参数配置：波特率9600，8位数据，1位停止，无校验位
USART_InitStructure.USART_BaudRate = 9600;
USART_InitStructure.USART_WordLength = USART_WordLength_8b;
USART_InitStructure.USART_StopBits = USART_StopBits_1b;
USART_InitStructure.USART_Parity = USART_Parity_No;
USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx; // 开启收发模式
USART_Init(USART1, &USART_InitStructure);
// 配置中断通道并分配抢占与响应优先级
NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; // 抢占优先级设定为1
NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;        // 响应优先级设定为1
NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
NVIC_Init(&NVIC_InitStructure);
// 开启串口非空中断，允许硬件在接收数据时触发中断服务
USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
// 正式使能串口1，开启飞控无线链路仿真
USART_Cmd(USART1, ENABLE);
}
// 串口1接收中断服务函数，提供小于100毫秒的高时效控制响应
void USART1_IRQHandler(void)
{
// 判断是否因接收缓冲区非空而触发中断
if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
{
// 瞬间读取单字节控制码并存入缓冲区
USART1_RX_BUF = USART_ReceiveData(USART1);
USART1_RX_FLAG = 1; // 置位全局接收标志，通知主循环解析
// 清除硬件中断挂起位
USART_ClearITPendingBit(USART1, USART_IT_RXNE);
}
}
