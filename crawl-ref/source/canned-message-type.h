#pragma once

/**
 * @brief 预设消息类型枚举
 * @details 定义了游戏中使用的预设消息类型，用于在适当时机向玩家显示标准化消息。
 *          这些消息通常用于技能效果、状态变化等场景。
 */
enum canned_message_type
{
    MSG_SOMETHING_APPEARS,          /**< 某物出现了 */
    MSG_NOTHING_HAPPENS,           /**< 什么也没有发生 */
    MSG_YOU_UNAFFECTED,            /**< 你不受影响 */
    MSG_YOU_RESIST,                /**< 你抵抗了效果 */
    MSG_YOU_PARTIALLY_RESIST,      /**< 你部分抵抗了效果 */
    MSG_TOO_BERSERK,               /**< 已过于狂暴 */
    MSG_TOO_CONFUSED,              /**< 已过于混乱 */
    MSG_PRESENT_FORM,              /**< 当前形态 */
    MSG_NOTHING_CARRIED,           /**< 没有携带任何物品 */
    MSG_CANNOT_DO_YET,             /**< 目前无法执行 */
    MSG_OK,                        /**< 操作成功 */
    MSG_UNTHINKING_ACT,            /**< 不假思索的行动 */
    MSG_NOTHING_THERE,             /**< 那里什么也没有 */
    MSG_NOTHING_CLOSE_ENOUGH,      /**< 没有足够接近的目标 */
    MSG_SPELL_FIZZLES,            /**< 法术失败了 */
    MSG_HUH,                      /**< 嗯？（无效操作）*/
    MSG_EMPTY_HANDED_ALREADY,      /**< 已经空手了 */
    MSG_EMPTY_HANDED_NOW,         /**< 现在空手了 */
    MSG_YOU_BLINK,                /**< 你闪烁了 */
    MSG_STRANGE_STASIS,            /**< 奇怪的停滞状态 */
    MSG_NO_SPELLS,                /**< 没有法术 */
    MSG_MANA_INCREASE,             /**< 魔力增加 */
    MSG_MANA_DECREASE,             /**< 魔力减少 */
    MSG_DISORIENTED,              /**< 方向迷失 */
    MSG_DETECT_NOTHING,           /**< 探测到什么也没有 */
    MSG_CANNOT_MOVE,              /**< 无法移动 */
    MSG_YOU_DIE,                  /**< 你死亡了 */
    MSG_GHOSTLY_OUTLINE,           /**< 幽灵般的轮廓 */
    MSG_FULL_HEALTH,              /**< 生命值已满 */
    MSG_FULL_MAGIC,               /**< 魔力值已满 */
    MSG_GAIN_HEALTH,              /**< 获得生命值 */
    MSG_GAIN_MAGIC,               /**< 获得魔力值 */
    MSG_MAGIC_DRAIN,              /**< 魔力被抽取 */
    MSG_SOMETHING_IN_WAY,         /**< 有东西挡路 */
    MSG_CANNOT_SEE,               /**< 无法看见 */
    MSG_GOD_DECLINES,             /**< 神祇拒绝了 */
    MSG_NO_AVAILABLE_SPACE,        /**< 没有可用空间 */
};
