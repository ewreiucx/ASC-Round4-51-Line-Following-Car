#ifndef __OLED_H__
#define __OLED_H__

typedef unsigned char u8;
typedef unsigned int  u16;

/* 软件 I2C */
void I2C_Start(void);
void I2C_Stop(void);
void I2C_WriteByte(u8 dat);

/* OLED 驱动 */
void OLED_WriteCmd(u8 cmd);
void OLED_WriteData(u8 dat);
void OLED_Init(void);
void OLED_SetPos(u8 x, u8 page);
void OLED_Clear(void);
void OLED_ShowChar(u8 x, u8 page, char c);
void OLED_ShowString(u8 x, u8 page, char *s);

#endif
