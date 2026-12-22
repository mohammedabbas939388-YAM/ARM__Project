#include <LPC21xx.H>
#include"header.h"
int id1;
void i2c_init(void)
{
PINSEL0|=0x50;//select i2c functionality P0.2 & P0.3 pins

I2CONSET=(1<<6);    //I2EN=1, AA=0 Master Mode

I2SCLH=I2SCLL=75;   //Std speed mode 100kbps)
 }
#define SI ((I2CONSET>>3)&1)

void i2c_send(u8 sa,u8 mr,u8 data)
{
/*step1: generate start condi*/

I2CONSET=(1<<5);//start

I2CONCLR=(1<<3);//clear SI

while(SI==0);

I2CONCLR=(1<<5);


/*step2: send SA+W & check ack*/

I2DAT=sa;//SA+W

I2CONCLR=(1<<3);//clear SI
                                                         
while(SI==0);

if(I2STAT==0x20){

uart0_tx_string("SendErr: SA+W\r\n");

goto exit;

}



/*step3: send mr_addr & check ack*/

I2DAT=mr;//mr addr

I2CONCLR=(1<<3);//clear

while(SI==0);

if(I2STAT==0x30){

uart0_tx_string("sendErr: Mr Addr\r\n");

goto exit;

}



/*step4: send data & check ack*/

I2DAT=data;//data

I2CONCLR=(1<<3);//clear

while(SI==0);

if(I2STAT==0x30){

uart0_tx_string("sendErr: Data\r\n");

//goto exit;

}

/*step5: generate stop condi*/

exit:

I2CONSET=(1<<4);//STO=1

I2CONCLR=(1<<3);//Clear SI flag

}


u8 i2c_receive(u8 sa, u8 mr){

u8 temp;

/*step1: generate start condi*/

I2CONSET=(1<<5);

I2CONCLR=(1<<3);

while(SI==0);

I2CONCLR=(1<<5);



/*step2: send SA+W & check ack*/

I2DAT=sa&0xFE;//SA+W

I2CONCLR=(1<<3);//clear SI

while(SI==0);
uart0_tx_string("Status received \r\n");
//id1=I2STAT;
// uart0_tx_integer(id1);

if(I2STAT==0x20){

uart0_tx_string("rec Err: SA+W\r\n");

goto exit;

}



/*step3: send mr_addr & check ack*/

I2DAT=mr;//mr addr

I2CONCLR=(1<<3);//clear

while(SI==0);

if(I2STAT==0x30){

 uart0_tx_string("rec Err: Mr Addr\r\n");

goto exit;

}


/*step4: start condi again*/

I2CONSET=(1<<5);

I2CONCLR=(1<<3);

while(SI==0);

I2CONCLR=(1<<5);



/*step5: send SA+R & check ack*/

I2DAT=sa;//SA+R

  I2CONCLR=(1<<3);//clear SI

  while(SI==0);

  if(I2STAT==0x48){

   uart0_tx_string("rec Err: SA+R\r\n");

   goto exit;

  }



/*step6: read data & send noack*/

I2CONCLR=(1<<3);//clear SI

while(SI==0);//waiting for data receive

temp=I2DAT;



/*step7: generate stop condi*/

exit:

I2CONSET=(1<<4);//STO=1

I2CONCLR=(1<<3);//Clear SI flag



/*step8: return data*/

return temp;

}


void i2c_read_buf(u8 sa,u8 mr,u8 *buf,u8 len)
{

    u8 i;

    /* START */

    I2CONSET=(1<<5);

    I2CONCLR=(1<<3);

    while(SI==0);

    I2CONCLR=(1<<5);



    /* Slave + Write */


    I2DAT=(sa&0XFE);

    I2CONCLR=(1<<3);

    while(SI==0);

    if(I2STAT==0x20)
{
uart0_tx_string("mult Err: SA+W\r\n");

        goto exit;

}

    /* Register */


    I2DAT=mr;

    I2CONCLR=(1<<3);

    while(SI==0);

    if(I2STAT==0x30){
   uart0_tx_string("mult Err: Mr Addr\r\n");

goto exit;

}



    /* Restart */


    I2CONSET=(1<<5);

    I2CONCLR=(1<<3);

    while(SI==0);

    I2CONCLR=(1<<5);



    /* Slave + Read */


    I2DAT=sa;

    I2CONCLR=(1<<3);

    while(SI==0);

     if(I2STAT==0x48){

   uart0_tx_string("mult Err: SA+R\r\n");

   goto exit;

  }
     /* Read bytes */

    for(i=0;i<len;i++)
    {

        if(i==(len-1))
        {
            /*
               Last byte
               send NACK

            */

            I2CONCLR=(1<<2);
        }

        else
        {

            /*
               More bytes
               send ACK

            */

            I2CONSET=(1<<2);

        }

        I2CONCLR=(1<<3);

        while(SI==0);
        buf[i]=I2DAT;

    }
exit:
    I2CONSET=(1<<4); /* STOP */
    I2CONCLR=(1<<3);

}
