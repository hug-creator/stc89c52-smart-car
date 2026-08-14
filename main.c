/**
 * ============================================================================
 * @file    main.c
 * @brief   智能小车主程序（STC89C52）
 *
 * 功能：双模式智能小车
 *   模式1 —— 循迹模式：沿黑色轨迹线自动行驶（YL-70 四路循迹传感器）
 *   模式2 —— 避障模式：检测前方障碍物并自动转向（YL-70 红外避障传感器）
 * 按键切换模式，LED 指示当前模式。
 *
 * 硬件资源（STC89C52，12MHz 晶振）：
 *   - 电机：双直流电机（L298N），软件 PWM 调速，方向 P1.0~P1.3
 *   - 循迹：YL-70 四路循迹传感器 P2.0~P2.3
 *   - 避障：YL-70 红外避障传感器 P2.4（左）、P2.5（右）
 *   - 按键：P2.6（模式切换）
 *   - LED：P2.7（亮 = 避障模式，灭 = 循迹模式）
 * ============================================================================
 */

#include <reg52.h>
#include "motor.h"
#include "tracking.h"
#include "avoid.h"

/* ============================ 引脚定义 ============================ */

sbit KEY_MODE = P2 ^ 6;         /* 模式切换按键（按下为低） */
sbit LED_MODE = P2 ^ 7;         /* 模式指示 LED */

/* ============================ 运动参数 ============================ */

#define BASE_SPEED      60      /* 循迹直线基础速度 */
#define TURN_DIFF       30      /* 循迹转向时两轮速度差 */
#define AVOID_SPEED     50      /* 避障模式前进速度 */

/* ============================ 运行模式 ============================ */

typedef enum {
    MODE_TRACK = 0,             /* 循迹模式 */
    MODE_AVOID,                 /* 避障模式 */
} RunMode;

static unsigned char g_mode = MODE_TRACK;

/* ============================ 软件延时 ============================ */

/**
 * @brief 毫秒级软件延时（忙等待，近似值，用于按键消抖 / LED 闪烁）
 * @param ms 延时毫秒数
 * @note  12MHz 晶振下约 1ms，实际值因编译器优化略有偏差
 */
void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 120; j++) {
            ;
        }
    }
}

/* ============================ 模式切换 ============================ */

/**
 * @brief 检测模式切换按键（带消抖）
 */
void check_mode_key(void)
{
    if (KEY_MODE == 0) {
        delay_ms(20);                       /* 消抖 */
        if (KEY_MODE == 0) {
            g_mode = (g_mode == MODE_TRACK) ? MODE_AVOID : MODE_TRACK;
            LED_MODE = (g_mode == MODE_AVOID) ? 1 : 0;
            while (KEY_MODE == 0) {
                ;                           /* 等待松开 */
            }
        }
    }
}

/* ============================ 循迹模式 ============================ */

/**
 * @brief 循迹：根据四路传感器状态控制两轮差速
 */
void track_run(void)
{
    LineState state = tracking_get_state();

    switch (state) {
    case LINE_STRAIGHT:
        motor_left(BASE_SPEED);
        motor_right(BASE_SPEED);
        break;
    case LINE_LEFT:                         /* 轻微左偏，左轮减速 */
        motor_left(BASE_SPEED - TURN_DIFF);
        motor_right(BASE_SPEED);
        break;
    case LINE_RIGHT:                        /* 轻微右偏，右轮减速 */
        motor_left(BASE_SPEED);
        motor_right(BASE_SPEED - TURN_DIFF);
        break;
    case LINE_HARD_LEFT:                    /* 严重左偏，原地左转 */
        motor_left(-BASE_SPEED);
        motor_right(BASE_SPEED);
        break;
    case LINE_HARD_RIGHT:                   /* 严重右偏，原地右转 */
        motor_left(BASE_SPEED);
        motor_right(-BASE_SPEED);
        break;
    case LINE_LOST:                         /* 丢失黑线，停车 */
    default:
        motor_stop();
        break;
    }
}

/* ============================ 避障模式 ============================ */

/**
 * @brief 避障：根据左右红外传感器控制转向
 * @note  正前方（可能左右都有）障碍时，先后退再右转，避免原地打转
 */
void avoid_run(void)
{
    ObstacleDir ob = avoid_check();

    switch (ob) {
    case OBSTACLE_NONE:                     /* 前方安全，直行 */
        motor_left(AVOID_SPEED);
        motor_right(AVOID_SPEED);
        break;
    case OBSTACLE_LEFT:                     /* 左前方有障碍，右转 */
        motor_left(AVOID_SPEED);
        motor_right(-AVOID_SPEED);
        break;
    case OBSTACLE_RIGHT:                    /* 右前方有障碍，左转 */
        motor_left(-AVOID_SPEED);
        motor_right(AVOID_SPEED);
        break;
    case OBSTACLE_FRONT:                    /* 正前方（左右都有）障碍 */
    default:
        /* 先后退脱离障碍区，再原地右转，避免左右都有障碍时原地打转 */
        motor_left(-AVOID_SPEED);
        motor_right(-AVOID_SPEED);
        delay_ms(300);                      /* 后退约 300ms */
        motor_left(AVOID_SPEED);
        motor_right(-AVOID_SPEED);
        delay_ms(300);                      /* 原地右转约 300ms */
        break;
    }
}

/* ============================ 主函数 ============================ */

void main(void)
{
    motor_init();                   /* 电机 PWM（定时器 0） */
    tracking_init();                /* 循迹传感器 */
    avoid_init();                   /* 避障传感器 */

    LED_MODE = 0;                   /* 初始循迹模式，LED 灭 */

    while (1) {
        check_mode_key();           /* 检测模式切换 */

        if (g_mode == MODE_TRACK) {
            track_run();            /* 循迹 */
        } else {
            avoid_run();            /* 避障 */
        }
    }
}
