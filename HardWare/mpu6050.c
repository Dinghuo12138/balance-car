#include "mpu6050.h"
#include "i2c.h"
//寄存器地址定义
#include "mpu6050reg.h"
#include <stdint.h>

#define MPU6050_ADDRESS 0xD0
#define MAX30102_ADDRESS 0xAE // I2C地址 (0x57<<1)


//指定寄存器写
void Sensor_WriteReg(uint16_t Sensor_add,uint8_t reg,uint8_t data){
	// myI2C_Start();
	// myI2C_SendByte(MPU6050_ADDRESS);
	// myI2C_ReceiveAck();
	// myI2C_SendByte(reg);
	// myI2C_ReceiveAck();
	// myI2C_SendByte(data);
	// myI2C_ReceiveAck();
	// myI2C_Stop();
	HAL_I2C_Mem_Write(&hi2c2, Sensor_add, reg, 1, &data, 1, 100);
}

//指定寄存器读

uint8_t Sensor_ReadReg(uint16_t Sensor_add,uint8_t reg){
	
	uint8_t data_read;
	
	// myI2C_Start();
	// myI2C_SendByte(MPU6050_ADDRESS);
	// myI2C_ReceiveAck();
	// myI2C_SendByte(reg);
	// myI2C_ReceiveAck();
	
	// myI2C_Start();
	// myI2C_SendByte(MPU6050_ADDRESS|0x01); 	//读写位置1，读
	// myI2C_ReceiveAck();
	// data_read=myI2C_ReceiveByte(); 				//接收指定寄存器的数据
	// myI2C_SendAck(1);						//主机给从机发送非应答，停止读

	// myI2C_Stop();
	HAL_I2C_Mem_Read(&hi2c2, Sensor_add, reg, 1, &data_read, 1, 100);
	return data_read;
}



/******************************************mpu6050*****************************************/
//mpu6050初始化
void mpu6050_init(){
	/*MPU6050寄存器初始化，需要对照MPU6050手册的寄存器描述配置，此处仅配置了部分重要的寄存器*/
	Sensor_WriteReg(MPU6050_ADDRESS,MPU6050_PWR_MGMT_1, 0x01);		//电源管理寄存器1，取消睡眠模式，选择时钟源为系统时钟源
	Sensor_WriteReg(MPU6050_ADDRESS,MPU6050_PWR_MGMT_2, 0x00);		//电源管理寄存器2，保持默认值0，所有轴均不待机
	Sensor_WriteReg(MPU6050_ADDRESS,MPU6050_SMPLRT_DIV, 0x04);		//采样率分频寄存器，配置采样率
	//----SMPLRT_DIV=陀螺仪输出频率/采样频率-1，采样频率=200，即delta_t=0.05s.
	Sensor_WriteReg(MPU6050_ADDRESS,MPU6050_CONFIG, 0x06);			//配置寄存器，配置DLPF,陀螺仪输出频率降为1000Hz
	Sensor_WriteReg(MPU6050_ADDRESS,MPU6050_GYRO_CONFIG, 0x18);	//陀螺仪配置寄存器，选择满量程为±2000°/s
	Sensor_WriteReg(MPU6050_ADDRESS,MPU6050_ACCEL_CONFIG, 0x18);	//加速度计配置寄存器，选择满量程为±16g
}
//获取mpu6050寄存器ID
uint8_t mpu6050_getID(void){
	return Sensor_ReadReg(MPU6050_ADDRESS,MPU6050_WHO_AM_I);
}


//获取寄存器中的数据
void mpu6050_GetValue(struct mpu6050_OUT *data){
	uint8_t buf[14];
	// for(i=0;i<14;i++){
	// 	buf[i]=Sensor_ReadReg(MPU6050_ADDRESS,MPU6050_ACCEL_XOUT_H+i);//循环接收数据0x3B->0x48
	// }
	HAL_I2C_Mem_Read(&hi2c2,MPU6050_ADDRESS,MPU6050_ACCEL_XOUT_H,I2C_MEMADD_SIZE_8BIT,buf,14,100);
	data->AccX=(int16_t)((uint16_t)buf[0]<<8|buf[1]);
	data->AccY=(int16_t)((uint16_t)buf[2]<<8|buf[3]);
	data->AccZ=(int16_t)((uint16_t)buf[4]<<8|buf[5]);
	data->temp=(int16_t)((uint16_t)buf[6]<<8|buf[7]);
	data->GyroX=(int16_t)((uint16_t)buf[8]<<8|buf[9]);
	data->GyroY=(int16_t)((uint16_t)buf[10]<<8|buf[11]);
	data->GyroZ=(int16_t)((uint16_t)buf[12]<<8|buf[13]);
}

