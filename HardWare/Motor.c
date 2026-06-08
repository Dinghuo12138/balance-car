#include "Motor.h"
#include "tim.h"                 
/**
  * 函    数：直流电机设置PWM
  * 参    数：n 指定左电机还是右电机，范围：1（左电机），2（右电机）
  * 参    数：PWM 要设置的PWM值，范围：-100~100（负数为反转）
  * 返 回 值：无
  */
void Motor_SetPWM(uint8_t n, int8_t duty)
{
	if (n == 1)			//指定左电机
	{
		if (duty >= 0)							//设置正转的PWM
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,GPIO_PIN_SET);	//PB12置高电平
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,GPIO_PIN_RESET);	//PB13置低电平
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,duty);				
		}
		else									//即设置反转的PWM
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,GPIO_PIN_RESET);	//PB12置低电平
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,GPIO_PIN_SET);	//PB13置高电平
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,-duty);					
		}
	}
	else if (n == 2)	//指定右电机
	{
		if (duty >= 0)							//设置正转的PWM
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_RESET);	//PB14置低电平
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,GPIO_PIN_SET);	//PB15置高电平
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2,duty);					
		}
		else									//即设置反转的PWM
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_SET);	//PB14置高电平
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,GPIO_PIN_RESET);	//PB15置低电平
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2,-duty);			
		}
	}
}
