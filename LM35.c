 #include <LPC21xx.H>
   #include"header.h"
   float read_temp(void)
   {
   int i=0;
   unsigned int adc_val;
   float temperature,vout,sum=0,avg;
   for(i=0;i<30;i++)
   {
  adc_val=adc_read(1);   // selecting channel 1
  vout=(adc_val*3.3)/1023;
  temperature=(vout*100);
  sum=sum+temperature;
  }
  avg=sum/30;
  return avg;
  }
