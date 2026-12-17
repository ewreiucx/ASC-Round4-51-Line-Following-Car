//我造小车？真的假的

//初始化
#include <REGX52.H>
#include "OLED.h"

//你真的喜欢调参吗？

char code kp[3]={3,2,1};
char code ki[3]={0,0,0};
char code kd[3]={0,0,0};

//系统
u8 process_flag=0;
u8 sys_state=0;
u8 sys_mode=1;
//独立按键
sbit key_front=P3^2;
sbit key_back=P3^3;
sbit key_ok=P3^4;
sbit key_exit=P3^5;
//队列
u8 key_now;
u8 xdata queue[4];
u8 q_in=0;
u8 q_out=0;
//传感器
sbit scan_left=P2^0;
sbit scan_middle=P2^1;
sbit scan_right=P2^2;
u8 scan_out;
//电机
sbit pwma = P1^0;
sbit ain1= P1^2;
sbit ain2 = P1^1;
sbit pwmb = P1^3;
sbit bin1 = P1^4;
sbit bin2 = P1^5;
sbit stby = P1^6;
//PID
char pid_p;
char pid_i;
char pid_d;
char pid_err;
char pid_last_err;
u8 pwm_a;
u8 pwm_b;

//函数声明
void queue_put(u8 i);
u8 queue_get(u8 *p);
void key_scan();
void motor_init(void);
void motor_set(char left, char right);
void scan_read();
void process();
void timer0_init();
void start_init();


//定时器0中断程序0.1ms
void timer0_isr() interrupt 1
{
	static u8 key_tick=0;
	static u8 pwm_tick=0;
	TH0=0xFF;
    TL0=0x9C; 
	//键盘
	key_tick++;
	if(key_tick>=100)
	{
		key_tick=0;
		key_scan();
	}
	if(sys_state==1)
	{
		if(pwm_a>pwm_tick) pwma=1; else pwma=0;
		if(pwm_b>pwm_tick) pwmb=1; else pwmb=0;
		pwm_tick++;
		if(pwm_tick>=100)
		{
			pwm_tick=0;
			process_flag=1;
		}
	}
}
void main()
{
	timer0_init();
	motor_init();
	OLED_Init();
	OLED_Clear();
	OLED_ShowString(0,0,"  MODE");
	OLED_ShowString(0,1,"->1:FAST");
	OLED_ShowString(0,2,"  2:MIDDLE");
	OLED_ShowString(0,3,"  3:SLOW");
	while(1)
	{
		if(queue_get(&key_now))
		{
			//菜单状态
			if(sys_state==0)
			{
				if(key_now==0)
				{
					if(sys_mode==1) sys_mode=3;
					else sys_mode--;
				}
				else if(key_now==1)
				{
					if(sys_mode==3) sys_mode=1;
					else sys_mode++;
				}
				else if(key_now==2)
				{
					OLED_Clear();
					OLED_ShowString(0,0,"  START");
					OLED_ShowString(0,1,"->CLEAN");
					start_init();
					sys_state=1;
				}
			}
			//行驶状态
			else if(sys_state==1)
			{
				if(key_now==2)
				{
					OLED_Clear();
					motor_init();
					OLED_ShowString(0,0,"  WAIT");
					OLED_ShowString(0,1,"->CONTINUE");
					sys_state=2;
				}
				else if(key_now==3)
				{
					OLED_Clear();
					OLED_ShowString(0,0,"  MODE");
					OLED_ShowString(0,1,"  1:FAST");
					OLED_ShowString(0,2,"  2:MIDDLE");
					OLED_ShowString(0,3,"  3:SLOW");
					sys_state=0;
				}
			}
			//暂停状态
			else if(sys_state==2)
			{
				if(key_now==2)
				{
					OLED_Clear();
					OLED_ShowString(0,0,"  START");
					OLED_ShowString(0,1,"->CLEAN");
					start_init();
					sys_state=1;
				}
			}
			if(sys_state==0)
			{
				OLED_ShowString(0,1,"  ");
				OLED_ShowString(0,2,"  ");
				OLED_ShowString(0,3,"  ");
				if(sys_mode==1) OLED_ShowString(0,1,"->");
				else if(sys_mode==2) OLED_ShowString(0,2,"->");
				else if(sys_mode==3) OLED_ShowString(0,3,"->");
			}
		}
		if(sys_state==1)
		{
			if(process_flag==1)
			{
				process();
				process_flag=0;
			}
		}
	}
}
//发车初始化
void start_init()
{
	motor_init();
	stby=1;
	pid_p=kp[sys_mode-1];
	pid_i=ki[sys_mode-1];
	pid_d=kd[sys_mode-1];
	pid_err=0;
	pid_last_err=0; 
	process_flag=0;
}
//电机初始化
void motor_init(void)
{
    stby = 0;
    ain1 = 0;
	ain2 = 0;
    bin1 = 0;
	bin2 = 0;
    pwma = 0;
	pwmb = 0;
}
//电机控制
void motor_set(char left, char right)
{
	//左轮
	if(left>0)
	{
		ain1=1;
		ain2=0;
		pwm_a=left;
	}
	else if(left<0)
	{
		ain1=0;
		ain2=1;
		pwm_a=-left;
	}
	else
	{
		ain1=0;
		ain2=0;
		pwm_a=0;
	}
	//右轮
	if(right>0)
	{
		bin1=1;
		bin2=0;
		pwm_b=right;
	}
	else if(right<0)
	{
		bin1=0;
		bin2=1;
		pwm_b=-right;
	}
	else
	{
		bin1=0;
		bin2=0;
		pwm_b=0;
	}
}
//传感器
void scan_read()
{
	scan_out=0;
	if(scan_left==0) scan_out|=0x04;
	if(scan_middle==0) scan_out|=0x02;
	if(scan_right==0) scan_out|=0x01;
}
//数据处理
void process()
{
	int out;
	char err;
	char left_process;
	char right_process;
	scan_read();
	switch(scan_out)
	{
		case 0x04:  //左黑
			err=-10;
			break;
		case 0x06:  //左中黑
			err=-5;
			break;
		case 0x02:  //中黑
			err=0;
			break;
		case 0x03:  //右中黑
			err=5;
			break;
		case 0x01:  //右黑
			err=10;
			break;
		//特殊情况	
		case 0x07:  //全黑
			err=0;
			break;
		case 0x05:  //左右黑
			err=0;
			break;
		case 0x00:  //全白
			if(pid_last_err>= 0)  motor_set(20,-20);
			else                  motor_set(-20,20);
			return;
	}
	//PID计算
	pid_err+=err;
	if(pid_err>100) pid_err=100;
	if(pid_err<-100) pid_err=-100;
	out=pid_p*err+pid_i*pid_err+pid_d*(err-pid_last_err);
	pid_last_err=err;
	//差速控制
	if(out>50) out=50;
	if(out<-50) out=-50;
	left_process=50+out;
	right_process=50-out;
	if(left_process>100) left_process=100;
	if(left_process<0) left_process=0;	
	if(right_process>100) right_process=100;
	if(right_process<0) right_process=0;
	motor_set(left_process, right_process);
}

//定时器0初始化,1ms
void timer0_init()
{
	TMOD&=0xF0;
	TMOD|=0x01;
	TH0=0xFF;
	TL0=0x9C;
	EA=1;
	ET0=1;
	TR0=1;
}

//入队
void queue_put(u8 i)
{
	u8 next;
	next=(q_in+1)%4;
	if(next==q_out) return;
	queue[q_in]=i;
	q_in=next;
}
//出队
u8 queue_get(u8 *p)
{
	if(q_in==q_out) return 0;
	*p=queue[q_out];
	q_out=(q_out+1)%4;
	return 1;
}
//独立按键扫描
void key_scan()
{
	u8 i;
	u8 key_read[4];
    static u8 key_last[4]={1,1,1,1};
    static u8 key_count[4]={0,0,0,0};
	key_read[0]=key_front;
	key_read[1]=key_back;
	key_read[2]=key_ok;
	key_read[3]=key_exit;
	for(i=0;i<4;i++)
	{
		if(key_read[i]!=key_last[i])
		{
			key_count[i]++;
			if(key_count[i]>=3)
			{
				if(key_read[i]==1) queue_put(i);
				key_count[i]=0;
				key_last[i]=key_read[i];
			}
		}
		else key_count[i]=0;
	}
}