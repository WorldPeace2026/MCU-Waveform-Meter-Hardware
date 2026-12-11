#include <math.h>
#include <reg52.h>
#define LCD_DATA_PORT P0
sfr ADC_CONTR = 0xBC;
sfr ADC_RES = 0xBD;
sfr P1ASF = 0x9D;//第一步：映射硬件地址
unsigned xdata  waveform[100]; // 1. 准备盒子，这个是用来装那个检测的实际的电平？那个啥
unsigned char i;
unsigned int max, min;
unsigned long sum;     // 用于算平均值
unsigned long sum_sq;  // 用于算有效值
unsigned int Vpp, Avg, RMS, FormFactor; // 存放最终结果，RMS的意思是root开方，mean平均，square平方
// 1. 请修正这三行，把名字放在等号左边，并加上分号
sbit KEY1 = P2^2; 
sbit KEY2 = P2^3;
sbit KEY3 = P2^4;
sbit LCD_RS = P2^6; 
sbit LCD_RW = P2^5; 
sbit LCD_EN = P2^7;

void InitADC(){
//编写初始化函数
	P1ASF = 0X01;  // 设置 P1.0 为模拟输入引脚,告诉单片机 P1 口的哪几个引脚要切换成“模拟输入”模式
	//（因为 P1 口默认通常是普通的数字 I/O 口）。但是要读取的是模拟信号

	ADC_CONTR =0X80;  //ADC_CONTR 的最高位（第 7 位）是电源控制位。
	ADC_RES = 0;        // 清除结果寄存器
}

unsigned int GetADCResult() {
	unsigned int volt_mv;
    ADC_CONTR = 0x88; // 开启电源并开始转换
    while((ADC_CONTR & 0x10) == 0); // 等待标志位变 1
	  volt_mv = (unsigned int)((unsigned long)ADC_RES *500 /255);//乘以500是为了让这个数有小数的作用，但实际上并不是小数，这么写就是为了不用进行小数的运算节省空间
    ADC_CONTR &= ~0x10; // 软件清零标志位
    return volt_mv; // 返回结果寄存器里的数值
}

/////////////////////////////////////
void Measure(){
//初始化中间变量
	sum =0;
	sum_sq =0;
	max = 0;
	min = 500;
	
	
	for(i =0;i<100;i++){
	//第一步调用函数写入电压数组
		waveform[i]= GetADCResult();
		//第二步，一边采集，一边累加总和平均值破拆
		sum += waveform[i];
		//第三步，累加平方和
		sum_sq += (unsigned long)waveform[i]*waveform[i];
		//第四步，筛选最大值
		if(waveform[i]>max){
		max = waveform[i];
		}
	  //fifth,min
		if(waveform[i]<min){
		min=waveform[i];
		}
		//end
	}
	Vpp = max - min;
	Avg = sum/100;
	RMS = sqrt(sum_sq/100);
	if(Avg!=0){
	FormFactor = (RMS*100)/Avg;
	}
	//大约延时 10ms-20ms 的函数
	
}

void DelayMs(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 1000; j++); // 简单的循环空跑
}



void LCD_Write_Cmd(unsigned char cmd) {
    // 1. 设置 RS 为低电平 (表示指令)
LCD_RS=0;
LCD_RW=0;


    // 2. 设置 RW 为低电平 (表示写入)
    
    // 3. 把 cmd 赋值给 LCD_DATA_PORT
    LCD_DATA_PORT =cmd;
    // 4. 产生一个 EN 的高脉冲 (EN=0 -> EN=1 -> EN=0)
LCD_EN=0;
DelayMs(1);
LCD_EN=1;
DelayMs(1);
LCD_EN=0;
    // 记得在 EN 变化之间加一个微小的延时 (DelayMs(1)) 确保屏幕反应得过来
}


void LCD_Write_Data(unsigned char cmd) {
// 1. 设置 RS 为高电平 (表示数据)
LCD_RS=1;
LCD_RW=0;


// 2. 设置 RW 为低电平 (表示写入)

 // 3. 把 cmd 赋值给 LCD_DATA_PORT
 LCD_DATA_PORT =cmd;
// 4. 产生一个 EN 的高脉冲 (EN=0 -> EN=1 -> EN=0)
LCD_EN=0;
DelayMs(1);
LCD_EN=1;
DelayMs(1);
LCD_EN=0;
 // 记得在 EN 变化之间加一个微小的延时 (DelayMs(1)) 确保屏幕反应得过来
}

void InitLCD() {

    // 1. 设置工作模式：8位数据口，显示2行，5x7点阵

    // 提示：二进制 0011 1000 -> 十六进制是 ?

    LCD_Write_Cmd(0x38); 
    // 2. 显示开关控制：开显示，不显示光标，光标不闪烁
    // 提示：我们在表格里看过的那个 0x0C
    LCD_Write_Cmd(0x0C); 
    // 3. 输入模式设置：写一个字，光标自动右移，屏幕不动
    // 提示：就是那个像电脑打字一样的模式 0x06
    LCD_Write_Cmd(0x06); 
    // 4. 清屏指令：清除所有显示，光标归位
    // 提示：最简单的那个指令，只有最后一位是1
    LCD_Write_Cmd(0x01); 
    // 5. 重要！清屏指令执行很慢，必须延时
    DelayMs(5);          

}



void LCD_ShowNum(unsigned char x,unsigned char y,unsigned int num){

if(x == 0){

//如果是第0行，起始地址是0X80
LCD_Write_Cmd(0x80 + y);}
else{//如果是第 1 行，起始地址是 0x80 + 0x40 (也就是0xC0)
LCD_Write_Cmd(0xC0+y);
}

//第二步，把数字拆开并显示
LCD_Write_Data('0'+num/100);
LCD_Write_Data('0'+(num/10)%10);
LCD_Write_Data('0'+num%10);
}

// 显示字符串函数 (例如显示 "Vpp:")
void LCD_ShowString(unsigned char x, unsigned char y, unsigned char *str){
    if(x == 0) {
        LCD_Write_Cmd(0x80 + y); // 第一行地址
    } else {
        LCD_Write_Cmd(0xC0 + y); // 第二行地址
    }
    while (*str != '\0') {       // 只要没遇到结束符
        LCD_Write_Data(*str++);  // 发送当前字符，手指移向下一个
    }
}

void main(){
		unsigned char mode = 0;
InitADC();// 0 none  1 三角 2 正弦 3=锯齿
	InitLCD(); // 开机先初始化屏幕

	while(1){
	//---按键1
		if (KEY1 == 0) {
    DelayMs(20); // 1. 去抖延时
    
    if (KEY1 == 0) { // 2. 再次确认（双重安检）
        mode = 1;    // 3. 标记模式
        Measure();   // 4. 执行测量
        // --- 4. 开始显示 (把刚才算出的结果印在屏幕上) ---
            
            // 第一行：显示 Vpp 和 Avg
            LCD_ShowString(0, 0, "Vpp:");    // 贴标签
            LCD_ShowNum(0, 4, Vpp);          // 填数字 (Vpp)
            
            LCD_ShowString(0, 8, "Avg:");    // 贴标签
            LCD_ShowNum(0, 12, Avg);         // 填数字 (Avg)
            
            // 第二行：显示 RMS 和 FF
            LCD_ShowString(1, 0, "RMS:");    // 贴标签
            LCD_ShowNum(1, 4, RMS);          // 填数字 (RMS)
            
            LCD_ShowString(1, 8, "FF :");    // 贴标签
            LCD_ShowNum(1, 12, FormFactor);  // 填数字 (FormFactor)
            // 注意：FF 显示在第 12 格，防止覆盖 RMS
        // 5. 死循环等待松手（如果不松手，程序这就停在这里，不会重复测）
        while(KEY1 == 0); 
    }
}
		if (KEY2 == 0) {
    DelayMs(20); // 1. 去抖延时
    
    if (KEY2 == 0) { // 2. 再次确认（双重安检）
        mode = 2;    // 3. 标记模式
        Measure();   // 4. 执行测量
        // --- 4. 开始显示 (把刚才算出的结果印在屏幕上) ---
            
            // 第一行：显示 Vpp 和 Avg
            LCD_ShowString(0, 0, "Vpp:");    // 贴标签
            LCD_ShowNum(0, 4, Vpp);          // 填数字 (Vpp)
            
            LCD_ShowString(0, 8, "Avg:");    // 贴标签
            LCD_ShowNum(0, 12, Avg);         // 填数字 (Avg)
            
            // 第二行：显示 RMS 和 FF
            LCD_ShowString(1, 0, "RMS:");    // 贴标签
            LCD_ShowNum(1, 4, RMS);          // 填数字 (RMS)
            
            LCD_ShowString(1, 8, "FF :");    // 贴标签
            LCD_ShowNum(1, 12, FormFactor);  // 填数字 (FormFactor)
            // 注意：FF 显示在第 12 格，防止覆盖 RMS
        // 5. 死循环等待松手（如果不松手，程序这就停在这里，不会重复测）
        while(KEY2 == 0); 
    }
}if (KEY3 == 0) {
    DelayMs(20); // 1. 去抖延时
    
    if (KEY3 == 0) { // 2. 再次确认（双重安检）
        mode = 3;    // 3. 标记模式
        Measure();   // 4. 执行测量
        // --- 4. 开始显示 (把刚才算出的结果印在屏幕上) ---
            
            // 第一行：显示 Vpp 和 Avg
            LCD_ShowString(0, 0, "Vpp:");    // 贴标签
            LCD_ShowNum(0, 4, Vpp);          // 填数字 (Vpp)
            
            LCD_ShowString(0, 8, "Avg:");    // 贴标签
            LCD_ShowNum(0, 12, Avg);         // 填数字 (Avg)
            
            // 第二行：显示 RMS 和 FF
            LCD_ShowString(1, 0, "RMS:");    // 贴标签
            LCD_ShowNum(1, 4, RMS);          // 填数字 (RMS)
            
            LCD_ShowString(1, 8, "FF :");    // 贴标签
            LCD_ShowNum(1, 12, FormFactor);  // 填数字 (FormFactor)
            // 注意：FF 显示在第 12 格，防止覆盖 RMS
        // 5. 死循环等待松手（如果不松手，程序这就停在这里，不会重复测）
        while(KEY3 == 0); 
    }
}}}

