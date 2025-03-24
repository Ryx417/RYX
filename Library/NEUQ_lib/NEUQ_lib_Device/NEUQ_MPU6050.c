#include "NEUQ_lib_include.h"

uint8_t NEUQ_MPU6050_init(void){
    NEUQ_Hard_IIC_init(Hard_IIC_1,100000);
    HAL_Delay(100);
    NEUQ_Hard_IIC_write_8bit_reg(Hard_IIC_1,0x68<<1,0x6B,0x00);

    // uint8_t data=0;
    // if(NEUQ_Hard_IIC_read_8bit_reg(Hard_IIC_1,0x68<<1,0x75,&data,1)==1){
    //     printf("get %X from MPU6050\n");
    // }
}