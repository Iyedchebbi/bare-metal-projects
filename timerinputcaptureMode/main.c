#include "stm32f4xx.h"

volatile unsigned int timestamp;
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
	/** timer input capture mode **/

//pa6 input capture channel 
	//alternate function af2
	
	//pa6 alternate function mode select
	GPIOA->MODER |= (1<<13);
	GPIOA->MODER &= ~(1<<12);
  //set the alternate f mode Pa6 to timer3 chaneL 1
	GPIOA->AFR [0] |= (1<<25);
	GPIOA->AFR [0] &= ~(1<<26);
	GPIOA->AFR [0] &= ~(1<<27);
	GPIOA->AFR [0] &= ~(1<<24);
	
	//enable clock timer3
	RCC->APB1ENR |=(1U<<1);
	//set the Prescaler for TIMER3
	TIM3->PSC = 1600-1;  //freq of timer 1000 hz = 1khz 1600000/1600 = 100000 hz = 10kh
	//set ch1 to input capture
	TIM3->CCMR1 |= (1U<<0);
	TIM3->CCMR1 &= (~(1<<0));
  //set ch1 to capture at every rising edge
	TIM3->CCER |= (1U<<0); 
	TIM3->CCER &=~(1<<1)&~(1<<3);

	//enable tim3
	TIM3 -> CR1 |=(1<<0);

	while(1){
		//waiting until raising edge is captured
		while(!(TIM3->SR & (1<<0))){}
			 timestamp = TIM3->CCR1;
	}
}