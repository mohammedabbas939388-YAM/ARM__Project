#include<lpc21xx.h>
#include"header.h"
     
void max_init()
{
   max_reset();        // To clear privious fifo wrt,read ,ovr countr

   i2c_send(max_write,REG_FIFO_WR_PTR,0x00); // sending slave addr+w to slave , 3
   i2c_send(max_write,REG_OVF_COUNTER,0x00);
   i2c_send(max_write,REG_FIFO_RD_PTR,0x00);

   i2c_send(max_write,REG_FIFO_CONFIG,0x40);     // FIFO configuration
   
    i2c_send(max_write,REG_SP02_CONFIG,0x27); // SPO2 Config ,ADC Range = 4096nA, Sample Rate = 100Hz,Pulse Width = 411us
   
    /* LED Current */
    i2c_send(max_write,REG_LED1_PA,0x24);
    i2c_send(max_write,REG_LED2_PA,0x24);

    i2c_send(max_write,REG_MODE_CONFIG,0x03); // sending slave addr+w ,send configure addr's , selecting spo2 mode (011)

    delay_ms(10);
}

void max_reset(void)
{
  i2c_send(max_write,REG_MODE_CONFIG,0x40);
            /* Wait until RESET bit clears */
    while(i2c_receive(max_read,REG_MODE_CONFIG) & 0x40);

    delay_ms(10);
}
void max_readfifo(MAX_ST *sample)
{
    u8 data[6];

     i2c_read_buf(max_read, REG_FIFO_DATA, data, 6);

       sample->red = (((u32)data[0]<<16) |   ((u32)data[1]<<8) |  data[2]) & 0x03FFFF;
  sample->ir =  (((u32)data[3]<<16) | ((u32)data[4]<<8) | data[5]) & 0x03FFFF;
}
