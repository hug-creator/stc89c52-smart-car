/**
 * ============================================================================
 * @file    avoid.c
 * @brief   红外避障传感器驱动实现（YL-70 壁障模块）
 *
 * 两个红外传感器分别位于小车左前方、右前方。
 * 输出为低电平表示检测到障碍物。
 * ============================================================================
 */

#include "avoid.h"

/**
 * @brief 初始化避障传感器：P2.4、P2.5 配置为准双向口
 */
void avoid_init(void)
{
    AVOID_LEFT  = 1;
    AVOID_RIGHT = 1;
}

/**
 * @brief 检测前方障碍物方向
 * @return 障碍物所在方向
 */
ObstacleDir avoid_check(void)
{
    unsigned char left  = AVOID_LEFT  ? 0 : 1;   /* 1 = 有障碍 */
    unsigned char right = AVOID_RIGHT ? 0 : 1;

    if (left && right) {
        return OBSTACLE_FRONT;      /* 左右都有：正前方 */
    } else if (left) {
        return OBSTACLE_LEFT;
    } else if (right) {
        return OBSTACLE_RIGHT;
    }
    return OBSTACLE_NONE;
}
