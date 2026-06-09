#include "stm32f1xx.h"  

void SEND_FUNCTION(char string[])
{
int i=0;  
while(string[i]!='\0')
{
    while((USART1->SR & (1<<7))==0);
    //WAITING
    USART1->DR=string[i];
    i++;
}
}
void main()
{
int state_of_A0=0;
int state_of_A1=0;
int prev0 = -1;
int prev1 = -1;
/*--------------------настроика USART1----------------------*/
RCC->APB2ENR = 0x0000000;
RCC->APB2ENR |=(1<<2);  //rcc for gpioA
RCC->APB2ENR |= (1<<0);  //AFIOEN: Alternate function I/O clock enable
RCC->APB2ENR |= (1<<14);  //USART1EN: USART1 clock enable
//INIT GPIO(for usart):
/*information about usart1:
PA9:USART1_TX
PA10:USART1_RX
*/
GPIOA->CRH = 0x44444444;
GPIOA->CRH |=(0xB<<4);
/*GPIOA->CRH |=(1<<4);
GPIOA->CRH |=(1<<5);    //нельзя просто записать пины надо полнусть перенастроит!!!!
GPIOA->CRH |=(1<<7);*/
GPIOA->CRH |=(0x4<<8);
//GPIOA->CRH |=(1<<10);


//setting USART itself:
/*boud rate:
we need boud=9600
f=8MHz
Mantissa=52
Fraction=1
*/

USART1->BRR = 0x0000;
USART1->BRR |=(52<<4);
USART1->BRR |=(1<<0);


//connecting modules inside of USART:
USART1->CR1 = 0x0000;
USART1->CR1 |=(1<<13);   //UE: USART enable
USART1->CR1 |=(1<<2);    //RE: Receiver enable
USART1->CR1 |=(1<<3);    //TE: Transmitter enable 


/*----------------настроика пинов для проверки нажата ли кнопка-----------------*/

/*надо настроит pa0 and pa1 as input*/
GPIOA->CRL = 0x44444444;
GPIOA->CRL |=(0x4<<0);
GPIOA->CRL |=(0x4<<4);

for(volatile int i=0;i<100000;i++);

SEND_FUNCTION("HELLO STM32\r\n");

//main loop:
while(1)
{

//проверка пинов,есть ли напряжение

if((GPIOA->IDR & (1<<0))!=0)
{state_of_A0=1;}
else
{state_of_A0=0;}

if((GPIOA->IDR & (1<<1))!=0)
{state_of_A1=1;}
else
{state_of_A1=0;}

/*
if (state_of_A0==1)
{SEND_FUNCTION("A0 is connected to the power\n");}
else
{SEND_FUNCTION("A0 is NOT connected to the power\n");}
if (state_of_A1==1)
{SEND_FUNCTION("A1 is connected to the power\n");}
else
{SEND_FUNCTION("A1 is NOT connected to the power\n");}
for(volatile int i=0;i<500000;i++);*/

if(state_of_A0 != prev0)
{
    SEND_FUNCTION(state_of_A0 ? "A0 ON\r\n" : "A0 OFF\r\n");
    prev0 = state_of_A0;
}
if(state_of_A1 != prev1)
{
    SEND_FUNCTION(state_of_A1 ? "A1 ON\r\n" : "A1 OFF\r\n");
    prev1 = state_of_A1;
}
}
}

























