//delay at pclk=15MHz
#include<lpc21xx.h>
typedef unsigned int uint;
void delay_sec(uint sec)
{
	 T0PR = 15000000 - 1;
	 T0TC=0;
	 T0PC=0;
	 T0TCR=1<<0;
	 while(T0TC<sec);
	 T0TCR=0;
}

void delay_ms(uint ms)
{

   T0PR=15000-1;//SELECT PRESCALE OR MAX VLUE
    //T0TCR=1<<1; // RESET TIMER 0
	    T0TC=0;
	    T0PC=0;
        T0TCR=1<<0;//START TIMER0
	while(T0TC<ms);
        T0TCR= 0;//STOP TIMER0
 }

