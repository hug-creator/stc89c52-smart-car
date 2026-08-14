/**
 * ============================================================================
 * @file    tracking.h
 * @brief   四路循迹传感器接口（YL-70）
 *
 * 传感器输出：位于黑线上方输出低电平（0），白色区域输出高电平（1）
 * 引脚：S1=P2.0（最左） S2=P2.1  S3=P2.2  S4=P2.3（最右）
 * ============================================================================
 */

#ifndef __TRACKING_H
#define __TRACKING_H

#include <reg52.h>

/* 循迹传感器引脚 */
sbit TRACK_S1 = P2 ^ 0;         /* 最左 */
sbit TRACK_S2 = P2 ^ 1;
sbit TRACK_S3 = P2 ^ 2;
sbit TRACK_S4 = P2 ^ 3;         /* 最右 */

/* 循迹状态 */
typedef enum {
    LINE_LOST = 0,              /* 丢线（全白或全黑） */
    LINE_STRAIGHT,              /* 直线 */
    LINE_LEFT,                  /* 轻微左偏 */
    LINE_RIGHT,                 /* 轻微右偏 */
    LINE_HARD_LEFT,             /* 严重左偏 */
    LINE_HARD_RIGHT,            /* 严重右偏 */
} LineState;

/**
 * @brief 初始化循迹传感器（P2.0~P2.3 为准双向口）
 */
void tracking_init(void);

/**
 * @brief 读取四路传感器，返回循迹状态
 */
LineState tracking_get_state(void);

#endif /* __TRACKING_H */
