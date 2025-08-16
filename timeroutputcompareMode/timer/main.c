#include "stm32f4xx.h"

void delay(unsigned int d){
	TIM2->CNT = 0;
	//write ur own application 
	while(TIM2->CNT < d);
}

int main(void){
	RCC -> CR = RCC -> CR | (1<<0);  // enabling the SysClock
	RCC -> AHB1ENR = RCC -> AHB1ENR | (1<<0);  // enabling the clock for the port A GPIOA
	
	GPIOA -> MODER = GPIOA->MODER | (1<<10) ;  //pa5 as output
	GPIOA ->OTYPER = 0x0000;
	GPIOA ->OSPEEDR = 0x00000000;
	/**configuring timer in the mcu **/
// Turn On clock for timer 2
	RCC-> APB1ENR |= (1<<0);
// disable timer counter
	TIM2 -> CR1 &= (~(1<<0));
//calclulate and load prescalar value
// prescaler - timepreiode - 1 tick of timer
//system clock is 16Mhz	- timer clock 16 mhz 
	// timer clock = 16000000 / 16000 precalar = 1khz and the period is : 1/1khz = 1ms
	TIM2->PSC = 16000-1;
//load autoreload value ARR value
	TIM2->ARR = 1000;
//turn on the timer counter
	TIM2 -> CR1 |= 1<<0;
//write ur own timer application

	while(1){
		GPIOA->ODR = GPIOA->ODR | (1<<5) ;
		delay(1000);
		GPIOA->ODR = GPIOA->ODR & (~(1<<5));
		delay(1000);
	}
}