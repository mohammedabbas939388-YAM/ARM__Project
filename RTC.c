#include <LPC21xx.H>
 #include"header.h"
  #define PCLK_HZ 15000000UL
   #define PREINT_V ((PCLK_HZ/32768UL)-1UL)
   #define PREFRAC_V (PCLK_HZ-((PREINT_V+1UL)*32768UL))
   void rtc_init(void)
   {
 CCR=0X02;
 PREINT=PREINT_V;
 PREFRAC=PREFRAC_V;
 HOUR=3;
 MIN=20;
 SEC=0;
 DOM=18;
 MONTH=12;
 YEAR=2026;
 CCR=0X01;
   }
   void rtc_get_time(unsigned int *h,unsigned int *m,unsigned int * s)
   {
  unsigned long ct0=CTIME0;
  *s=ct0&0x3F;
  *m=(ct0>>8)&0x3F;
  *h=(ct0>>16)&0x1F;
  }
  void rtc_get_date(unsigned int * d,unsigned int * mon,unsigned int * y)
  {
  *d=DOM;
  *mon=MONTH;
  *y=YEAR;
  }
