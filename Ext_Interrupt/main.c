#include <stdio.h>
#include "stm32f4xx.h"

void delay(long d){
	while(d--);
}

int main(void){
	RCC->CR |= (1<<0); // sys clock controller
	RCC->AHB1ENR |= (1<<0);
	GPIOA->MODER |= (1<<10);
	GPIOA -> OTYPER =0x0000;
	/**configure the external interrupt**/
	
  //	0.PC13 EXTI = user pushbutton : enabling ext interrupt for this pc13 pin
	//  1.Enable mask bit of interrupt
	EXTI -> IMR |= (1<<13);
	//  2. Set the Trigger configuration for exti bcs our user push button works on pull up mode
	EXTI ->FTSR |= (1<<13); //enable the falling edge trigger signal
	EXTI ->RTSR &= ~(1<<13); //disable the rising edge trigger signal
	//3 . enable clock for  syscfg controller 
	RCC ->APB2ENR |= (1<<14);  // periph register clock controller
	//4. Select the interrupt source
	SYSCFG ->EXTICR[3] |= 1<<5;
	//5. Enable the interrupt (NVIC)
	NVIC_EnableIRQ(EXTI15_10_IRQn);
	//6. Set the Periority for interrupt
	NVIC_SetPriority( EXTI15_10_IRQn ,15);
	
	while(1){
	/*GPIOA->ODR = GPIOA->ODR | (1<<5);
	delay(1000000);
	GPIOA->ODR = GPIOA->ODR & (~(1<<5));
  delay(1000000);*/
		
		
	}
}
void EXTI15_10_IRQHandler(){
	delay(80000);
	if(EXTI->PR & (1<<13)){
		EXTI->PR |=1<<13;
	}
	GPIOA->ODR = GPIOA->ODR ^ (1<<5);
}
