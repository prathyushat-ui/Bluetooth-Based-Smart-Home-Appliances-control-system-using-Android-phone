//UART0 driver
#include<lpc21xx.h>
#include<stdio.h>
#include"uart0_hdr.h"
extern uint m;
void uart0_init(uint baud)
{
	     uint pclk,dlv;//dlv= Divisor latch value
	
       if(VPBDIV==0)
	        pclk=15000000;
			 else if(VPBDIV==1)
				  pclk=60000000;
			 else if(VPBDIV==2)
				  pclk=30000000;    //select pclk value based on VPBDIV
			 
			 
			 dlv=pclk/(16*baud);  // calculate baud val
			 
			 PINSEL0|=0X00000005;     // Configuring txd0(p0.0) and rxd0(p0.1)  using pinsel
			 
			 U0LCR=0x83;        //  DLAB(7)=1; UNLOCK BAUD SETTINGS     WLS(1,0)=11; selects 8 bit data frame
			 U0DLL=dlv&0xff;     // lower byte of baud rate clk
			 U0DLM=dlv>>8&0xff;  // higher byte of baud rate clk
			 U0LCR=0x03;         // DLAB(7)=0; lock baud rate settings 
			  
 }

 void uart0_tx(uchar data)
 {
      U0THR=data;
      while(THRE==0);
  }	 		 
void uart0_tx_string(char *p)
{
	while(*p)
	{
		uart0_tx(*p);
		p++;
	}
}
uchar uart0_rx()
{
	
	  while(RDR==0)
		{
			if(m==1)   // breaks to monitoring RDR and return back to manual mode
				return 0;
		}
	  return U0RBR;
}
