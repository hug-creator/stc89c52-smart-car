/**
 * ============================================================================
 * @file    motor.h
 * @brief   直流电机驱动接口（STC89C52，软件 PWM）
 * ============================================================================
 */

#ifndef __MOTOR_H
#define __MOTOR_H

#include <reg52.h>

/* 引脚定义：L298N 电机驱动
 * IN1/IN2/IN3/IN4 控制方向，ENA/ENB 输入 PWM 控制转速 */
sbit MOTOR_IN1 = P1 ^ 0;        /* 左轮 IN1 */
sbit MOTOR_IN2 = P1 ^ 1;        /* 左轮 IN2 */
sbit MOTOR_IN3 = P1 ^ 2;        /* 右轮 IN3 */
sbit MOTOR_IN4 = P1 ^ 3;        /* 右轮 IN4 */
sbit MOTOR_ENA = P1 ^ 4;        /* 左轮使能（PWM） */
sbit MOTOR_ENB = P1 ^ 5;        /* 右轮使能（PWM） */

/* 速度范围（占空比 0~100） */
#define SPEED_MAX       100

/**
 * @brief 初始化电机（配置定时器 0 软件 PWM，周期 10ms，分辨率 1%）
 */
void motor_init(void);

/**
 * @brief 设置左右轮速度（占空比）
 * @param left  左轮占空比 0~100
 * @param right 右轮占空比 0~100
 * @note  负值表示反转，由调用方在方向引脚上处理
 */
void motor_set_speed(unsigned char left, unsigned char right);

/**
 * @brief 设置左轮方向与速度
 * @param speed 速度（带符号，-100 ~ +100，负值反转）
 */
void motor_left(signed char speed);

/**
 * @brief 设置右轮方向与速度
 * @param speed 速度（带符号，-100 ~ +100，负值反转）
 */
void motor_right(signed char speed);

/**
 * @brief 刹车（所有方向引脚拉低）
 */
void motor_stop(void);

#endif /* __MOTOR_H */
