#pragma once

#include "tag-version.h"

/**
 * @brief 怪物行为类型枚举
 * @details 定义了怪物可能的行为状态，包括睡眠、游荡、追击、逃跑等。
 *          注意：某些状态仅在创建时设置，不应当在游戏过程中动态更改。
 *          行为状态决定了怪物的 AI 决策逻辑。
 */
enum beh_type
{
    BEH_SLEEP,         /**< 睡眠：怪物正在睡觉，不会主动行动 */
    BEH_WANDER,       /**< 游荡：怪物在区域内随机游荡 */
    BEH_SEEK,          /**< 追击：怪物正在追击目标 */
    BEH_FLEE,          /**< 逃跑：怪物正在逃离威胁 */
    BEH_CORNERED,     /**< 被困：想要逃跑但被障碍物或怪物挡住 */
#if TAG_MAJOR_VERSION == 34
    BEH_PANIC,         /**< 恐慌：类似逃跑但不会远离 */
    BEH_LURK,          /**< 潜伏：保持静止直到被发现或敌人靠近 */
#endif
    BEH_RETREAT,       /**< 撤退：类似逃跑但无法攻击时 */
    BEH_WITHDRAW,     /**< 撤离：被命令撤退的盟友（不会响应攻击）*/
    BEH_BATTY,        /**< 乱飞：像蝙蝠一样随机扑腾一小段时间 */
    NUM_BEHAVIOURS,   /**< 合法行为状态的最大数量 */
    BEH_CHARMED,       /**< 被魅惑：敌对但被魅惑（仅创建时使用）*/
    BEH_FRIENDLY,     /**< 友好：创建时设置（仅创建时使用）*/
    BEH_GOOD_NEUTRAL, /**< 良性中立：创建时设置（仅创建时使用）*/
    BEH_NEUTRAL,       /**< 中立：创建时设置（仅创建时使用）*/
    BEH_HOSTILE,       /**< 敌对：创建时设置（仅创建时使用）*/
    BEH_GUARD,         /**< 守卫：创建时设置，怪物是守卫（仅创建时使用）*/
    BEH_COPY,          /**< 复制：从召唤者复制行为（仅创建时使用）*/
};
