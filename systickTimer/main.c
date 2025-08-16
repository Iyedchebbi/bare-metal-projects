//Periodic interrupts using systick timer of arm cortex m processor
//PA5 ON BOARD Led toggling out of systick interru^pt ( DSO -> Pa5) 
#include "stm32f4xx.h"

/*void delay(long d){
	
	while(d--);
	
}*/
int main(void){
	RCC -> CR |= (1<<0);
	RCC -> AHB1ENR |= (1<<0);
	GPIOA->MODER |=(1<<10);
	GPIOA->OTYPER =0x0000;
	GPIOA->OSPEEDR =0x00000000;
	/*** Systick Timer configurations***/
	SysTick -> CTRL = SysTick ->CTRL | (1<<0) | (1<<1) | (1<<2) ;
	SysTick -> LOAD = (160000-1);
	
	while(1){}
	
}
void SysTick_Handler (void){
	GPIOA -> ODR = GPIOA->ODR ^ (1<<5);
}