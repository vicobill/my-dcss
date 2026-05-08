/** @file mon-attitude-type.h
 * @brief 怪物态度类型枚举
 * @details 定义怪物对玩家的态度：敌对、中立、友好等，影响怪物的行为逻辑。
 */

#pragma once

#include "tag-version.h"

/** @brief 怪物态度类型
 *  @details 区分怪物对玩家的敌对程度：从完全敌对到完全友好，以及特殊的傀儡状态。
 */
enum mon_attitude_type
{
    ATT_HOSTILE,                       /**< 敌对，大多数情况下的默认值 */
    ATT_NEUTRAL,                       /**< 中立 */
#if TAG_MAJOR_VERSION == 34
    ATT_OLD_STRICT_NEUTRAL,            /**< 严格中立，不攻击玩家。原由 Jiyva 使用 */
#endif
    ATT_GOOD_NEUTRAL,                  /**< 善良中立，不攻击友方 */
    ATT_FRIENDLY,                      /**< 友好（被驯服或主动创造） */

    ATT_MARIONETTE,                    /**< 暗影傀儡状态（临时）。被视为友方阵营，其击杀提供经验值，
                                           但无友好生物的施法限制。 */
};
