/* VS Code IntelliSense compatibility header for REGX52.H.
   Keil C51 uses the real header via INCDIR; this file is only picked up by cpptools from the source folder. */
/*--------------------------------------------------------------------------
AT89X52.H

Header file for the low voltage Flash Atmel AT89C52 and AT89LV52.
Copyright (c) 1988-2002 Keil Elektronik GmbH and Keil Software, Inc.
All rights reserved.
--------------------------------------------------------------------------*/

#ifndef __AT89X52_H__
#define __AT89X52_H__

/*------------------------------------------------
Byte Registers
------------------------------------------------*/
volatile unsigned char P0;
volatile unsigned char SP;
volatile unsigned char DPL;
volatile unsigned char DPH;
volatile unsigned char PCON;
volatile unsigned char TCON;
volatile unsigned char TMOD;
volatile unsigned char TL0;
volatile unsigned char TL1;
volatile unsigned char TH0;
volatile unsigned char TH1;
volatile unsigned char P1;
volatile unsigned char SCON;
volatile unsigned char SBUF;
volatile unsigned char P2;
volatile unsigned char IE;
#define P3 0xB0
volatile unsigned char IP;
volatile unsigned char T2CON;
volatile unsigned char T2MOD;
volatile unsigned char RCAP2L;
volatile unsigned char RCAP2H;
volatile unsigned char TL2;
volatile unsigned char TH2;
volatile unsigned char PSW;
volatile unsigned char ACC;
volatile unsigned char B;

/*------------------------------------------------
P0 Bit Registers
------------------------------------------------*/
volatile unsigned char P0_0 = 0x80;
volatile unsigned char P0_1 = 0x81;
volatile unsigned char P0_2 = 0x82;
volatile unsigned char P0_3 = 0x83;
volatile unsigned char P0_4 = 0x84;
volatile unsigned char P0_5 = 0x85;
volatile unsigned char P0_6 = 0x86;
volatile unsigned char P0_7 = 0x87;

/*------------------------------------------------
PCON Bit Values
------------------------------------------------*/
#define IDL_    0x01

#define STOP_   0x02
#define PD_     0x02    /* Alternate definition */

#define GF0_    0x04
#define GF1_    0x08
#define SMOD_   0x80

/*------------------------------------------------
TCON Bit Registers
------------------------------------------------*/
volatile unsigned char IT0 = 0x88;
volatile unsigned char IE0 = 0x89;
volatile unsigned char IT1 = 0x8A;
volatile unsigned char IE1 = 0x8B;
volatile unsigned char TR0 = 0x8C;
volatile unsigned char TF0 = 0x8D;
volatile unsigned char TR1 = 0x8E;
volatile unsigned char TF1 = 0x8F;

/*------------------------------------------------
TMOD Bit Values
------------------------------------------------*/
#define T0_M0_   0x01
#define T0_M1_   0x02
#define T0_CT_   0x04
#define T0_GATE_ 0x08
#define T1_M0_   0x10
#define T1_M1_   0x20
#define T1_CT_   0x40
#define T1_GATE_ 0x80

#define T1_MASK_ 0xF0
#define T0_MASK_ 0x0F

/*------------------------------------------------
P1 Bit Registers
------------------------------------------------*/
volatile unsigned char P1_0 = 0x90;
volatile unsigned char P1_1 = 0x91;
volatile unsigned char P1_2 = 0x92;
volatile unsigned char P1_3 = 0x93;
volatile unsigned char P1_4 = 0x94;
volatile unsigned char P1_5 = 0x95;
volatile unsigned char P1_6 = 0x96;
volatile unsigned char P1_7 = 0x97;
volatile unsigned char T2 = 0x90;       /* External input to Timer/Counter 2, clock out */
volatile unsigned char T2EX = 0x91;       /* Timer/Counter 2 capture/reload trigger & dir ctl */

/*------------------------------------------------
SCON Bit Registers
------------------------------------------------*/
volatile unsigned char RI = 0x98;
volatile unsigned char TI = 0x99;
volatile unsigned char RB8 = 0x9A;
volatile unsigned char TB8 = 0x9B;
volatile unsigned char REN = 0x9C;
volatile unsigned char SM2 = 0x9D;
volatile unsigned char SM1 = 0x9E;
volatile unsigned char SM0 = 0x9F;

/*------------------------------------------------
P2 Bit Registers
------------------------------------------------*/
volatile unsigned char P2_0 = 0xA0;
volatile unsigned char P2_1 = 0xA1;
volatile unsigned char P2_2 = 0xA2;
volatile unsigned char P2_3 = 0xA3;
volatile unsigned char P2_4 = 0xA4;
volatile unsigned char P2_5 = 0xA5;
volatile unsigned char P2_6 = 0xA6;
volatile unsigned char P2_7 = 0xA7;

/*------------------------------------------------
IE Bit Registers
------------------------------------------------*/
volatile unsigned char EX0 = 0xA8;       /* 1=Enable External interrupt 0 */
volatile unsigned char ET0 = 0xA9;       /* 1=Enable Timer 0 interrupt */
volatile unsigned char EX1 = 0xAA;       /* 1=Enable External interrupt 1 */
volatile unsigned char ET1 = 0xAB;       /* 1=Enable Timer 1 interrupt */
volatile unsigned char ES = 0xAC;       /* 1=Enable Serial port interrupt */
volatile unsigned char ET2 = 0xAD;       /* 1=Enable Timer 2 interrupt */
volatile unsigned char EA = 0xAF;       /* 0=Disable all interrupts */

/*------------------------------------------------
P3 Bit Registers (Mnemonics & Ports)
------------------------------------------------*/
volatile unsigned char P3_0 = 0xB0;
volatile unsigned char P3_1 = 0xB1;
volatile unsigned char P3_2 = 0xB2;
volatile unsigned char P3_3 = 0xB3;
volatile unsigned char P3_4 = 0xB4;
volatile unsigned char P3_5 = 0xB5;
volatile unsigned char P3_6 = 0xB6;
volatile unsigned char P3_7 = 0xB7;
volatile unsigned char RXD = 0xB0;       /* Serial data input */
volatile unsigned char TXD = 0xB1;       /* Serial data output */
volatile unsigned char INT0 = 0xB2;       /* External interrupt 0 */
volatile unsigned char INT1 = 0xB3;       /* External interrupt 1 */
volatile unsigned char T0 = 0xB4;       /* Timer 0 external input */
volatile unsigned char T1 = 0xB5;       /* Timer 1 external input */
volatile unsigned char WR = 0xB6;       /* External data memory write strobe */
volatile unsigned char RD = 0xB7;       /* External data memory read strobe */

/*------------------------------------------------
IP Bit Registers
------------------------------------------------*/
volatile unsigned char PX0 = 0xB8;
volatile unsigned char PT0 = 0xB9;
volatile unsigned char PX1 = 0xBA;
volatile unsigned char PT1 = 0xBB;
volatile unsigned char PS = 0xBC;
volatile unsigned char PT2 = 0xBD;

/*------------------------------------------------
T2CON Bit Registers
------------------------------------------------*/
volatile unsigned char CP_RL2 = 0xC8;      /* 0=Reload, 1=Capture select */
volatile unsigned char C_T2 = 0xC9;       /* 0=Timer, 1=Counter */
volatile unsigned char TR2 = 0xCA;       /* 0=Stop timer, 1=Start timer */
volatile unsigned char EXEN2 = 0xCB;       /* Timer 2 external enable */
volatile unsigned char TCLK = 0xCC;       /* 0=Serial clock uses Timer 1 overflow, 1=Timer 2 */
volatile unsigned char RCLK = 0xCD;       /* 0=Serial clock uses Timer 1 overflow, 1=Timer 2 */
volatile unsigned char EXF2 = 0xCE;       /* Timer 2 external flag */
volatile unsigned char TF2 = 0xCF;       /* Timer 2 overflow flag */

/*------------------------------------------------
T2MOD Bit Values
------------------------------------------------*/
#define DCEN_   0x01    /* 1=Timer 2 can be configured as up/down counter */
#define T2OE_   0x02    /* Timer 2 output enable */

/*------------------------------------------------
PSW Bit Registers
------------------------------------------------*/
volatile unsigned char P = 0xD0;
volatile unsigned char F1 = 0xD1;
volatile unsigned char OV = 0xD2;
volatile unsigned char RS0 = 0xD3;
volatile unsigned char RS1 = 0xD4;
volatile unsigned char F0 = 0xD5;
volatile unsigned char AC = 0xD6;
volatile unsigned char CY = 0xD7;

/*------------------------------------------------
Interrupt Vectors:
Interrupt Address = (Number * 8) + 3
------------------------------------------------*/
#define IE0_VECTOR	0  /* 0x03 External Interrupt 0 */
#define TF0_VECTOR	1  /* 0x0B Timer 0 */
#define IE1_VECTOR	2  /* 0x13 External Interrupt 1 */
#define TF1_VECTOR	3  /* 0x1B Timer 1 */
#define SIO_VECTOR	4  /* 0x23 Serial port */

#define TF2_VECTOR	5  /* 0x2B Timer 2 */
#define EX2_VECTOR	5  /* 0x2B External Interrupt 2 */

#endif
