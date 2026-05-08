/** @file rng-type.h
 * @brief 随机数生成器类型枚举
 * @details 定义不同用途的随机数生成器，确保游戏逻辑、UI、系统特定操作和地牢生成的随机性相互独立。
 */

#pragma once

#include "branch-type.h"

namespace rng
{
    /** @brief 随机数生成器类型
     *  @details 按用途区分的独立随机数生成器：
     *  GAMEPLAY 用于游戏效果；UI 用于界面随机化；SYSTEM_SPECIFIC 用于平台相关操作（如鬼魂）；
     *  LEVELGEN 用于地牢生成（每个分支独立），SUB_GENERATOR 为不保存的辅助生成器。
     */
    enum rng_type {
        GAMEPLAY,        /**< 游戏效果通用随机 */
        UI,              /**< UI 界面随机化 */
        SYSTEM_SPECIFIC, /**< 系统特异性随机（如鬼魂） */
        SPARE2,          /**< 备用随机数生成器 2 */
        SPARE3,          /**< 备用随机数生成器 3 */
        LEVELGEN,        /**< 地牢生成随机（分支 0） */
        NUM_RNGS = LEVELGEN + NUM_BRANCHES, /**< 总生成器数 = LEVELGEN + 每个分支一个 */
        SUB_GENERATOR,   /**< 不保存的子生成器（超过 NUM_RNGS） */
        ASSERT_NO_RNG,   /**< 调试工具，断言不应使用随机数 */
    };
}
