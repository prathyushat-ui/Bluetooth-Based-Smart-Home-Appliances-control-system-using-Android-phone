/* controlling home appliances remotely in 2 modes 1) Bluetooth mode and 2)Manual mode  
Change mode using mode switch sw3 and status led off: BT mode ,ON: manual mode
Note: BULB ,FAN and MODE(mode status led) are active low leds*/
#include<lpc21xx.h>
#include "uart0_hdr.h"
void eint0_handler(void)__irq;
void eint0_init(void);
void  config_eint0(void);
#define  BULB  1<<17
#define  FAN   1<<18
#define  MODE  1<<19
#define  BS  (IOPIN0>>14&1)
#define  FS  (IOPIN0>>15&1)
unsigned int m=0,bs=0,fs=0;
char op;
void eint0_handler()__irq
{
	m=!m;  //  toggles mode   m=0: Bluetooth mode , m=1 : Manual mode  
	EXTINT=1<<0;//  clears interrupt flag
	VICVectAddr=0;
}

int main()
{
	eint0_init();      // initializes  external interrupt 
	config_eint0();    // configures ext intr 
	uart0_init(9600);  // initializes uart0 
	IODIR0=BULB|FAN|MODE; // configures p0.17(BULB),p0.18(LED) and p0.19(MODE) as o/p
	IOSET0=BULB|FAN|MODE; // clears leds 
	uart0_tx_string("Menu to control appliances");
	uart0_tx_string("\r\na.TURN ON BULB "); 
	uart0_tx_string("\r\nb.TURN OFF BULB "); 
	uart0_tx_string("\r\nc.TURN ON FAN"); 
	uart0_tx_string("\r\nd.TURN OFF FAN "); 
	while(1)
	{
   while(m==0)//Bluetooth mode
	{   
		  IOSET0=MODE;// MODE :Turn off 
		  op=uart0_rx();//  takes option from user 
		  uart0_tx_string("\r\n");  
   		uart0_tx(op); //displays option back on screen
		  switch(op)
			{
				case 'a': IOCLR0=BULB;  // Turns ON BULB
				          bs=1;         // sets bulb status flag  ; helps to toggle state of bulb in manual mode
				          uart0_tx_string("\r\nBULB ON"); break;
				case 'b': IOSET0=BULB;  //Turns OFF BULB
				          bs=0;         // clears bulb status flag
	                uart0_tx_string("\r\nBULB OFF");break;
        case 'c': IOCLR0=FAN;	  // Turns ON FAN 
                  fs=1;				  //sets fan status flag
	                uart0_tx_string("\r\nFAN ON");break;
				case 'd': IOSET0=FAN;   //Turns OFF FAN
				          fs=0;         //clears fan status flag
	                uart0_tx_string("\r\nFAN OFF");break;
			}
		}
	  while(m==1)  //Manual mode 
		{
			  IOCLR0=MODE; //   MODE: Turn ON
			  if(BS==0)    //waits to press Bulb Switch
				{
					while(BS==0);//waits to release Bulb Switch
					bs=!bs;      // toggles Bulb status 
					if(bs)       //if bs==1
					{
						IOCLR0=BULB; //Turn on Bulb
						uart0_tx_string("\r\nBULB ON"); 
					}
					else
					{
						IOSET0=BULB; //Turn off Bulb
	          uart0_tx_string("\r\nBULB OFF");
					}
				}
				if(FS==0) //  Monitors Fan switch press
				{
					while(FS==0);// Monitors Fan Switch release
					fs=!fs;     // Toggles Fan status based on this
					if(fs)      // if fs==1
					{
						IOCLR0=FAN;  // Turns ON flag
						uart0_tx_string("\r\nFAN ON"); 
					}
					else
					{
						IOSET0=FAN; //Turns OFF flag
	          uart0_tx_string("\r\nFAN OFF");
					}
				}
			}
	}
}
      			
