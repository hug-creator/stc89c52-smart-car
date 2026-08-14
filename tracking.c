/**
 * ============================================================================
 * @file    tracking.c
 * @brief   四路循迹传感器驱动实现（YL-70）
 *
 * 判定优先级（从极端到一般）：
 *   - 四路全黑 -> 十字路口 / 终点 -> LINE_LOST
 *   - S1 黑 -> 严重左偏   S4 黑 -> 严重右偏
 *   - S2 黑 -> 轻微左偏   S3 黑 -> 轻微右偏
 *   - S2、S3 黑 -> 直线
 *   - 全白 -> 丢线 -> LINE_LOST
 * ============================================================================
 */

#include "tracking.h"

/**
 * @brief 初始化循迹传感器：P2.0~P2.3 配置为准双向口
 * @note  51 的 P0~P3 默认为准双向口，这里只需确保初始电平为高
 */
void tracking_init(void)
{
    TRACK_S1 = 1;
    TRACK_S2 = 1;
    TRACK_S3 = 1;
    TRACK_S4 = 1;
}

/**
 * @brief 读取四路传感器，返回循迹状态
 * @note  位于黑线上输出低电平，因此取反得到"是否在黑线上"
 */
LineState tracking_get_state(void)
{
    unsigned char s1 = TRACK_S1 ? 0 : 1;    /* 1 = 在黑线上 */
    unsigned char s2 = TRACK_S2 ? 0 : 1;
    unsigned char s3 = TRACK_S3 ? 0 : 1;
    unsigned char s4 = TRACK_S4 ? 0 : 1;

    /* 四路全黑：十字路口 / 停止线 */
    if (s1 && s2 && s3 && s4) {
        return LINE_LOST;
    }

    /* 严重偏移 */
    if (s1) {
        return LINE_HARD_LEFT;
    }
    if (s4) {
        return LINE_HARD_RIGHT;
    }

    /* 轻微偏移 */
    if (s2 && !s3) {
        return LINE_LEFT;
    }
    if (s3 && !s2) {
        return LINE_RIGHT;
    }

    /* 中间两路都在黑线上：直线 */
    if (s2 && s3) {
        return LINE_STRAIGHT;
    }

    /* 全部不在黑线上：丢失 */
    return LINE_LOST;
}
