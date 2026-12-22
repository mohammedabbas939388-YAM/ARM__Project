#include<lpc21xx.h>
#include"header.h"

/************ uart_init************/
void uart0_init(unsigned int baud)
{
int pclk,result=0;
  if(VPBDIV==0x0)
  pclk=15000000;

  else if(VPBDIV==0x1)
  pclk=60000000;

  else if(VPBDIV==0x2)
  pclk=30000000;
result=pclk/(16*baud);
PINSEL0|=0X05;
U0LCR=0X83;
U0DLL=(result&0xff);
U0DLM=((result>>8)&0xff);
U0LCR=0x03;
}

/************ uart_tx************/
#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
U0THR=data;
while(THRE==0);
}

/************ uart_rx************/
#define RDR (U0LSR&1)
unsigned char uart0_rx()
{
while(RDR==0);
return U0RBR;
}

/************ uart_tx_stringt************/
void uart0_tx_string(char *ptr)
{
while(*ptr!=0)
{
uart0_tx(*ptr);
ptr++;
}
}

/************ uart_rx_stringt************/
void uart0_rx_string(signed char *p,signed int max_size)
{
char ch;
int i;
for(i=0;i<max_size;i++)
{
while(RDR==0);
ch=U0RBR;
uart0_tx(ch);
p[i]=ch;
if(p[i]=='\r')
break;
}
p[i]='\0';
}

/************ uart_tx_integer************/
void uart0_tx_integer(signed int num)
{
char a[10];
int i;
if(num<0)
{
uart0_tx('-');
num=-num;
 }
 if(num==0)
 {
 uart0_tx('0');
 return ;
 }
 for(i=0;num;num=num/10,i++)
 {
 a[i]=(num%10)+48;
 }
 for(i=i-1;i>=0;i--)
 uart0_tx(a[i]);
}
