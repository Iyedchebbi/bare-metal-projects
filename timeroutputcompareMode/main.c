#include "stm32f4xx.h"


int main(void){
	
	//PA5 configured as output compare mode of timer -> AF1
	//GPIOA clock enable
   RCC->AHB1ENR |=(1U<<0);	
	//PA5 alternate function mode select
	GPIOA->MODER |= (1U<<11);
	GPIOA->MODER &= (~(1U<<10));
	//config PA5 as time2 ch1 af1
	GPIOA->AFR [0] |= (1<<20);
	GPIOA->AFR [0] &= ~(1<<21);
	GPIOA->AFR [0] &= ~(1<<22);
	GPIOA->AFR [0] &= ~(1<<23);
	//TIME2 clock enable
	RCC->APB1ENR |= (1<<0);
	//toggle on match of timer ARR and ctn registers
	TIM2->CCMR1 |= (1<<4);
	TIM2->CCMR1 |= (1<<5);
	TIM2->CCMR1 &= ~(1<<6);

	//output compare signal on
	TIM2 ->CCER |= (1<<0);
	/**SYS Clock at 16Mhz = 16 000 000 hz*/
	//freq of timer to be 1000hz -> time period = 1ms 
	TIM2->PSC = 16000 - 1;
	//configure the match to happen at 1 seconds 
	TIM2 ->ARR =1000-1;
	//time cnt register to be 0
	TIM2 ->CNT =0;
	//turn on timer
	TIM2 -> CR1 |=(1<<0);
	while(1){
		
	}
}