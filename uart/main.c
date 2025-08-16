#include "stm32f4xx.h"
#include "stdint.h"
#define baudrate 115200
#define SYS_CLK  16000000
uint8_t data ;
int main(void){
	//UART - USART  : PA2 - TX
	//USART : PA3 - RX
	//internal ocillator for system clock of STM32F4
	RCC->CR |= (1<<0);
	//GPIO Clock enabled for UART TX pin   PA2 - GPIOA
	RCC->AHB1ENR |=1<<0;
	//Alternate function mode slelect for UART Tx pin PA2
	GPIOA->MODER |= (1<<5);
	GPIOA->MODER &= ~(1<<4);
	//Alternate function mode select for UART Rx pin PA3
	GPIOA->MODER |= (1<<7);
	GPIOA->MODER &= ~(1<<6);
	//alternate function select mode to be UART tx channel AF7 : PA2 TO uart2 tx channel
	GPIOA->AFR[0] |= (1<<8) | (1<<9) | (1<<10);
	GPIOA->AFR[0] &= ~(1<<11);
	//alternate function select mode to be UART RX channel AF7 : PA3 TO uart2 rx channel
	GPIOA->AFR[0] |= (1<<12) | (1<<13) | (1<<14);
	GPIOA->AFR[0] &= ~(1<<15);
	//usart2 clock enable
	RCC->APB1ENR |= (1<<17);
	//baudrate of uasrt2 to be 115200
	USART2->BRR = ((SYS_CLK * (baudrate/2U))/baudrate);
	//tx enable 
	USART2->CR1 |= (1<<3);
	//rx enable 
  USART2->CR1 |= (1<<2);
	//enable the RX interrupt
	USART2->CR1 |= (1<<5);
	//usart2 enable
	USART2->CR1 |= (1<<13);
 //enable the interrupt  of usart2 in NVIC Controller
  NVIC_EnableIRQ(USART2_IRQn);
while(1){
		/**pooling methode **/
		//recieve a byte of data in uart bus
	/*	while(!(USART2->SR&(1<<5))){}  // wait till the rx buffer is not empty 
    data = USART2 ->DR ;
		// wait till the tx buffer is empty 
		while(!(USART2->SR&(1<<7))){}  
		//write same data  byte recieved to uarst bus through usart tx 
	  USART2 ->DR = data;*/
	}
}

void USART2_IRQHandler (void)
{
		while(!(USART2->SR&(1<<5))){}
    data = USART2 ->DR ;
		while(!(USART2->SR&(1<<7))){}  
	  USART2 ->DR = data;
}