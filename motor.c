/**
 * ============================================================================
 * @file    motor.c
 * @brief   直流电机驱动实现（STC89C52，软件 PWM）
 *
 * STC89C52 无硬件 PWM，这里用定时器 0 中断实现软件 PWM：
 *   - 定时器 0 每 100us 进一次中断（12MHz 晶振，12T 模式）
 *   - 一个 PWM 周期 = 100 次中断 = 10ms（即 100Hz）
 *   - 占空比 0~100，分辨率 1%
 * ============================================================================
 */

#include "motor.h"

/* 定时器 0 重装值：100us（12MHz 晶振下 1 机器周期 = 1us，100 个计数） */
#define TIMER0_RELOAD    (65536UL - 100UL)   /* 0xFF9C */

/* PWM 占空比（由中断服务程序使用） */
volatile unsigned char g_duty_left  = 0;    /* 左轮占空比 */
volatile unsigned char g_duty_right = 0;    /* 右轮占空比 */
volatile unsigned char g_pwm_tick   = 0;    /* 当前 PWM 节拍 0~99 */

/**
 * @brief 定时器 0 中断服务：生成两路软件 PWM
 */
void timer0_isr(void) interrupt 1
{
    /* 重装定时器初值 */
    TH0 = (unsigned char)(TIMER0_RELOAD >> 8);
    TL0 = (unsigned char)(TIMER0_RELOAD & 0xFF);

    /* PWM 节拍递增，满 100 归零 */
    g_pwm_tick++;
    if (g_pwm_tick >= 100) {
        g_pwm_tick = 0;
    }

    /* 根据占空比控制使能引脚：节拍 < 占空比则输出高电平 */
    MOTOR_ENA = (g_pwm_tick < g_duty_left)  ? 1 : 0;
    MOTOR_ENB = (g_pwm_tick < g_duty_right) ? 1 : 0;
}

/**
 * @brief 初始化电机：配置定时器 0，启动 PWM
 */
void motor_init(void)
{
    /* 定时器 0，模式 1（16 位定时） */
    TMOD &= 0xF0;               /* 清 T0 控制位 */
    TMOD |= 0x01;               /* T0 = 模式 1 */

    /* 装载初值 */
    TH0 = (unsigned char)(TIMER0_RELOAD >> 8);
    TL0 = (unsigned char)(TIMER0_RELOAD & 0xFF);

    /* 使能定时器 0 中断与总中断 */
    ET0 = 1;
    EA  = 1;

    /* 方向引脚初始拉低，使能引脚初始低电平 */
    MOTOR_IN1 = 0;
    MOTOR_IN2 = 0;
    MOTOR_IN3 = 0;
    MOTOR_IN4 = 0;
    MOTOR_ENA = 0;
    MOTOR_ENB = 0;

    /* 启动定时器 0 */
    TR0 = 1;
}

/**
 * @brief 设置左右轮速度（占空比，无方向）
 */
void motor_set_speed(unsigned char left, unsigned char right)
{
    if (left > SPEED_MAX)  left  = SPEED_MAX;
    if (right > SPEED_MAX) right = SPEED_MAX;

    g_duty_left  = left;
    g_duty_right = right;
}

/**
 * @brief 设置左轮方向与速度（带符号）
 */
void motor_left(signed char speed)
{
    if (speed >= 0) {
        /* 正转 */
        MOTOR_IN1 = 1;
        MOTOR_IN2 = 0;
        g_duty_left = (unsigned char)speed;
    } else {
        /* 反转 */
        MOTOR_IN1 = 0;
        MOTOR_IN2 = 1;
        g_duty_left = (unsigned char)(-speed);
    }
}

/**
 * @brief 设置右轮方向与速度（带符号）
 */
void motor_right(signed char speed)
{
    if (speed >= 0) {
        /* 正转 */
        MOTOR_IN3 = 1;
        MOTOR_IN4 = 0;
        g_duty_right = (unsigned char)speed;
    } else {
        /* 反转 */
        MOTOR_IN3 = 0;
        MOTOR_IN4 = 1;
        g_duty_right = (unsigned char)(-speed);
    }
}

/**
 * @brief 刹车（方向引脚拉低，占空比清零）
 */
void motor_stop(void)
{
    MOTOR_IN1 = 0;
    MOTOR_IN2 = 0;
    MOTOR_IN3 = 0;
    MOTOR_IN4 = 0;
    g_duty_left  = 0;
    g_duty_right = 0;
}
