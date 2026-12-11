#include <reg52.h>
#include <intrins.h>
#include <math.h>

#define LCD_DATA_PORT P0
sbit LCD_RS = P2^6;
sbit LCD_RW = P2^5;
sbit LCD_EN = P2^7;

sbit KEY1 = P2^2;
sbit KEY2 = P2^3;
sbit KEY3 = P2^4;

sbit ADC_WR = P3^6;
sbit ADC_RD = P3^7;
#define ADC_DATA_PORT P1

unsigned int Vpp, Avg, RMS, FormFactor;
unsigned int waveform[20];

void DelayMs(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 110; j++);
}

void LCD_Write_Cmd(unsigned char cmd) {
    LCD_RS=0; LCD_RW=0; LCD_DATA_PORT=cmd;
    LCD_EN=0; DelayMs(1); LCD_EN=1; DelayMs(1); LCD_EN=0;
}

void LCD_Write_Data(unsigned char dat) {
    LCD_RS=1; LCD_RW=0; LCD_DATA_PORT=dat;
    LCD_EN=0; DelayMs(1); LCD_EN=1; DelayMs(1); LCD_EN=0;
}

void InitLCD() {
    DelayMs(10);
    LCD_Write_Cmd(0x38);
    DelayMs(1);
    LCD_Write_Cmd(0x0C);
    DelayMs(1);
    LCD_Write_Cmd(0x06);
    DelayMs(1);
    LCD_Write_Cmd(0x01);
    DelayMs(10);
}

void LCD_ShowString(unsigned char x, unsigned char y, char *str){
    if(x == 0) LCD_Write_Cmd(0x80 + y);
    else LCD_Write_Cmd(0xC0 + y);
    while (*str != '\0') LCD_Write_Data(*str++);
}

void LCD_ShowNum(unsigned char x, unsigned char y, unsigned int num){
    if(x == 0) LCD_Write_Cmd(0x80 + y);
    else LCD_Write_Cmd(0xC0 + y);
    LCD_Write_Data('0' + num/100);
    LCD_Write_Data('0' + (num/10)%10);
    LCD_Write_Data('0' + num%10);
}

unsigned int GetADCResult() {
    unsigned char val;
    ADC_WR = 0;
    _nop_(); _nop_();
    ADC_WR = 1;
    DelayMs(1);
    ADC_DATA_PORT = 0xFF;
    ADC_RD = 0;
    _nop_(); _nop_();
    val = ADC_DATA_PORT;
    ADC_RD = 1;
    return (unsigned int)((unsigned long)val * 500 / 255);
}

void Measure(){
    unsigned char i;
    unsigned int max = 0, min = 500;
    unsigned long sum = 0, sum_sq = 0;
    unsigned int diff=0,sum_abs=0;

    LCD_ShowString(0, 0, "Measuring...    ");

    // === 步骤 1：只管采集数据 ===
    for(i = 0; i < 20; i++){
        waveform[i] = GetADCResult(); // 存进数组
        sum += waveform[i];           // 累加总和
        
        // 顺便找最大最小值
        if(waveform[i] > max) max = waveform[i];
        if(waveform[i] < min) min = waveform[i];
        
        DelayMs(1); // 保持采样间隔
    }

    // === 关键点：采集结束，立刻计算平均值 ===
    Avg = sum / 20;    // 这时候 sum 已经是总数了，算出来的 Avg 是准的
    Vpp = max - min;   // 峰峰值也可以先算好

    // === 步骤 2：回头去直流，算 RMS ===
    // 注意：平方和 sum_sq 要确保是 0 (定义时已初始化，这里不用动)
    for(i = 0; i < 20; i++){
        // 这里用刚才算好的 Avg 来做减法
        if (waveform[i] > Avg) {
            diff = waveform[i] - Avg; 
        } else {
            diff = Avg - waveform[i]; 
        }
        
        // 累加纯净信号的平方
        sum_sq += (unsigned long)diff * diff;
				sum_abs +=diff;
			}

    // === 步骤 3：最后开根号 ===
    RMS = sqrt(sum_sq / 20);
    
    // 计算波形因数
    if(sum_abs!= 0) FormFactor = (RMS * 100) / (sum_abs/20);
}
void main(){
    InitLCD();
    LCD_ShowString(0, 0, "Select Mode...  ");

    while(1){
        if (KEY1 == 0) {
            DelayMs(20);
            if (KEY1 == 0) {
                Measure();
                LCD_ShowString(0, 0, "Vpp:");
                LCD_ShowNum(0, 4, Vpp);
                LCD_ShowString(0, 8, "Avg:");
                LCD_ShowNum(0, 12, Avg);
                LCD_ShowString(1, 0, "RMS:");
                LCD_ShowNum(1, 4, RMS);
                LCD_ShowString(1, 8, "FF :");
                LCD_ShowNum(1, 12, FormFactor);
                while(KEY1 == 0);
            }
        }
        if (KEY2 == 0) {
            DelayMs(20);
            if (KEY2 == 0) {
                Measure();
                LCD_ShowString(0, 0, "Vpp:");
                LCD_ShowNum(0, 4, Vpp);
                LCD_ShowString(0, 8, "Avg:");
                LCD_ShowNum(0, 12, Avg);
                LCD_ShowString(1, 0, "RMS:");
                LCD_ShowNum(1, 4, RMS);
                while(KEY2 == 0);
            }
        }
        if (KEY3 == 0) {
            DelayMs(20);
            if (KEY3 == 0) {
                Measure();
                LCD_ShowString(0, 0, "Vpp:");
                LCD_ShowNum(0, 4, Vpp);
                LCD_ShowString(0, 8, "Avg:");
                LCD_ShowNum(0, 12, Avg);
                LCD_ShowString(1, 0, "RMS:");
                LCD_ShowNum(1, 4, RMS);
                while(KEY3 == 0);
            }
        }
    }
}