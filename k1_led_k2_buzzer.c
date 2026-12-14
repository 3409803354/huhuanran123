/*====================================================================
 *  功能：不使用定时器/定时器中断
 *        K1：按一下 LED 亮，再按一下灭（触发式切换）
 *        K2：按一下蜂鸣器响，再按一下停（触发式切换）
 *  平台：51 单片机（STC89C52 / AT89C52，12MHz）
 *  说明：蜂鸣器发声靠软件延时翻转 IO 产生方波，未使用任何定时器
 *====================================================================*/

#include <REG52.H>

/* ----- 引脚定义：按你的开发板实际连接修改这几行 ----- */
sbit K1   = P3^2;      // 按键 K1，按下为低电平
sbit K2   = P3^3;      // 按键 K2，按下为低电平
sbit LED  = P2^0;      // LED，低电平点亮
sbit BEEP = P2^5;      // 蜂鸣器，低电平导通（PNP 驱动常见接法）

/* ----- 有效电平：如果你的板子相反，把 0/1 对调即可 ----- */
#define LED_ON   0
#define LED_OFF  1
#define BEEP_ON  0
#define BEEP_OFF 1

/* 软件延时：不调用任何定时器 */
void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = ms; i > 0; i--)
        for (j = 110; j > 0; j--);
}

void delay_us(unsigned int us)
{
    while (us--)
        ;
}

void main(void)
{
    bit led_on  = 0;   // LED 状态：1 亮 / 0 灭
    bit beep_on = 0;   // 蜂鸣器状态：1 响 / 0 停
    bit k1_lock = 0;   // 按键锁：防止长按连续触发
    bit k2_lock = 0;

    LED  = LED_OFF;
    BEEP = BEEP_OFF;

    while (1)
    {
        /* ---- K1：消抖 + 边沿触发切换 ---- */
        if (K1 == 1)
        {
            k1_lock = 0;              // 松开，解锁
        }
        else if (k1_lock == 0)
        {
            delay_ms(20);             // 软件消抖，未用定时器
            if (K1 == 0)
            {
                led_on = !led_on;     // 按一下翻转一次
                k1_lock = 1;          // 上锁，直到松开
            }
        }

        /* ---- K2：消抖 + 边沿触发切换 ---- */
        if (K2 == 1)
        {
            k2_lock = 0;
        }
        else if (k2_lock == 0)
        {
            delay_ms(20);
            if (K2 == 0)
            {
                beep_on = !beep_on;
                k2_lock = 1;
            }
        }

        /* ---- 输出 LED ---- */
        if (led_on)
            LED = LED_ON;
        else
            LED = LED_OFF;

        /* ---- 输出蜂鸣器：响的时候持续翻转 IO 产生方波 ---- */
        if (beep_on)
        {
            BEEP = !BEEP;
            delay_us(200);            // 决定音调，可自行调整
        }
        else
        {
            BEEP = BEEP_OFF;
        }
    }
}
