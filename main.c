#include <LPC21xx.H>
#include<stdio.h>
#include "header.h"

#define LED 1<<24;
#define BUZ 1<<25;

MAX_ST sensor;      // structure variable
s16 ir_filtered;
#define SPO2_LIMIT 95
u8 spo2 = 0;

unsigned int hh,mm,ss;
unsigned int day,month,year;
unsigned int hh12;
char a[100];
char* ampm;
char line[40];
float avg1;
int tem_threshold=38;
float spo2_threshold=90;  

int main(void)
{
char data[100];
    u16 sensor_count  = 0;
u16 rtc_count =0;
    uart0_init(9600);   // UART    
    i2c_init();             //I2C
    max_init();   // max30102
    SpO2_Init();   // max30102
rtc_init();   //rtc
    adc_init(); //adc
read_temp(); //
IODIR0|= (1<<25|1<<26);
   IOSET0 = LED;
    IOCLR0 = BUZ;

    while(1)
    {

/************ MAX30102 ************/
        max_readfifo(&sensor);
       SpO2_Process(sensor.red, sensor.ir);
        spo2 = Get_SpO2();
        sensor_count++;
rtc_count++;
        /************ Every 1 Second ************/
       if(sensor_count >= 100)
       {
           sensor_count = 0;
     sprintf(data,"spo2:%d\r\n",spo2);
uart0_tx_string(data);
}

if(rtc_count>=200)
{
uart0_tx_string("RTC condition entered\r\n");
rtc_count=0;
 rtc_get_time(&hh,&mm,&ss);
  rtc_get_date(&day,&month,&year);
  ampm=(hh>=12)?"PM":"AM";
  hh12=hh%12;
  if(hh12==0)
  hh12=12;
 
  sprintf(line,"%02u:%02u:%02u %s %02u|%02u|%02u",hh12,mm,ss,ampm,day,month,year%100);
  uart0_tx_string((char*)line);
  uart0_tx_string("\r\n");

   avg1=read_temp();

   if(avg1>tem_threshold)
{
IOCLR0=LED;
IOSET0=BUZ;
uart0_tx_string("\r\nLED is ON");
uart0_tx_string("\r\nBUZZZR is ON");
uart0_tx_string("\r\ntempararture is too HIGH\r\n");
uart0_tx_string("patient is in danger\r\n");
}
else
{
IOSET0=LED;
IOCLR0=BUZ;
uart0_tx_string("\r\nLED is OFF");
uart0_tx_string("\r\nBUZZZR is OFF");
uart0_tx_string("\r\ntempararture is NORMAL");
uart0_tx_string("\r\nPatient is SAFE\r\n");
}
   sprintf(a,"temperature:%.2f\r\n",avg1);
 uart0_tx_string((char*)a);
 }
  delay_ms(10);
}
}
