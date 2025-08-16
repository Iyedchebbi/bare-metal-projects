#include "stm32f446xx.h"

void delay(long d){
	while(d--);
}

int main(void){
	RCC -> CR = RCC -> CR | (1<<0);  // enabling the SysClock
	RCC -> AHB1ENR = RCC -> AHB1ENR | (1<<0);  // enabling the clock for the port A GPIOA
	
	GPIOA -> MODER = GPIOA->MODER | (1<<10) ;  //pa5 as output
	GPIOA ->OTYPER = 0x0000
	GPIOA ->OSPEEDR = 0x00000000

	while(1){
		GPIOA->ODR = GPIO->ODR | (1<<5) ;
		delay(1000000)
		GPIOA->ODR = GPIO->ODR & (~(1<<5));
		delay(1000000)
	}
}