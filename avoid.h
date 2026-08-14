/**
 * ============================================================================
 * @file    avoid.h
 * @brief   红外避障传感器接口（YL-70 壁障模块）
 *
 * 传感器输出：检测到障碍物输出低电平（0），无障碍输出高电平（1）
 * 引脚：左避障=P2.4，右避障=P2.5
 * ============================================================================
 */

#ifndef __AVOID_H
#define __AVOID_H

#include <reg52.h>

/* 红外避障传感器引脚 */
sbit AVOID_LEFT  = P2 ^ 4;      /* 左前方 */
sbit AVOID_RIGHT = P2 ^ 5;      /* 右前方 */

/* 避障方向 */
typedef enum {
    OBSTACLE_NONE = 0,          /* 前方无障碍 */
    OBSTACLE_LEFT,              /* 左前方有障碍 */
    OBSTACLE_RIGHT,             /* 右前方有障碍 */
    OBSTACLE_FRONT,             /* 正前方有障碍 */
} ObstacleDir;

/**
 * @brief 初始化避障传感器（P2.4、P2.5 为准双向口）
 */
void avoid_init(void);

/**
 * @brief 检测前方障碍物方向
 */
ObstacleDir avoid_check(void);

#endif /* __AVOID_H */
