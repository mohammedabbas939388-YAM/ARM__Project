#include<lpc21xx.h>
#include"header.h"

#define BUFFER_SIZE 50 // 50 samples
#define IR_FINGER_MIN 50000UL  // min IR level (below this range weak signal)
#define IR_SAT 250000UL   //   max IR level  
#define SPO2_INV 0

static u32 red_buf[BUFFER_SIZE];
static u32 ir_buf[BUFFER_SIZE];

static u8 index = 0;
static u8 spo2 = SPO2_INV;

void SpO2_Init(void)
{
    u8 i;

    index = 0;
    spo2 = SPO2_INV;

    for(i = 0; i < BUFFER_SIZE; i++)
    {
        red_buf[i] = 0;
        ir_buf[i] = 0;
    }
}

void SpO2_Process(u32 red, u32 ir)
{
    u8 i;

    u32 red_dc = 0;
    u32 ir_dc = 0;

    u32 red_ac = 0;
    u32 ir_ac = 0;

    float R;
    float value;

    red_buf[index] = red;
    ir_buf[index] = ir;

    index++;

    if(index < BUFFER_SIZE)
        return;

    index = 0;

    /* Calculate DC components */
    for(i = 0; i < BUFFER_SIZE; i++)
    {
        red_dc += red_buf[i];
        ir_dc += ir_buf[i];
    }

    red_dc /= BUFFER_SIZE;
    ir_dc /= BUFFER_SIZE;

    /* Calculate average AC deviation */
    for(i = 0; i < BUFFER_SIZE; i++)
    {
        if(red_buf[i] > red_dc)
            red_ac += red_buf[i] - red_dc;
        else
            red_ac += red_dc - red_buf[i];

        if(ir_buf[i] > ir_dc)
            ir_ac += ir_buf[i] - ir_dc;
        else
            ir_ac += ir_dc - ir_buf[i];
    }

    red_ac /= BUFFER_SIZE;
    ir_ac /= BUFFER_SIZE;
if(ir_dc <IR_FINGER_MIN || ir_dc >IR_SAT)
{
spo2=SPO2_INV;
return ;
}

    if(red_dc == 0 || ir_dc == 0)
        return;

    if(red_ac == 0 || ir_ac == 0)
        return;

    R = ((float)red_ac / red_dc) /
        ((float)ir_ac / ir_dc);

    value = 110.0f - 25.0f * R;  //calibration formula

    if(value > 100.0f)
        value = 100.0f;

    if(value < 0.0f)
        value = 0.0f;

    spo2 = (u8)value;
}

u8 Get_SpO2(void)
{
    return spo2;
}
