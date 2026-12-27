#include<lpc21xx.h>
void eint0_handler(void)__irq;
void eint0_init()
{
	PINSEL1|=0X01; //configures p0.16 as o/p
	EXTMODE=1;     //Selects Edge trigger
	EXTPOLAR=0;    //Selects Falling edge to trigger interrupt
}
void  config_eint0()
{
	VICIntSelect=0;  //configires interrupt as IRQ
	VICVectCntl0= 1<<5 | 14;  // Enables slot and selects EINT0
	VICVectAddr0=(unsigned int)eint0_handler;// Stores ISR function Address
  VICIntEnable=1<<14;// Enable External Interrupt EINT0
}

