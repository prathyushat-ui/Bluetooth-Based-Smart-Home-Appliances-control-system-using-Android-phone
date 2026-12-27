//UART0 hdr file
typedef unsigned int uint;
typedef unsigned char uchar;
#define THRE  (U0LSR>>5&1)
#define RDR    (U0LSR&1)
void uart0_init(uint baud);
void uart0_tx(uchar data);
void uart0_tx_string(char *p);
uchar uart0_rx(void);
