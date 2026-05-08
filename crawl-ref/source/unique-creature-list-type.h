/** @file unique-creature-list-type.h
 * @brief 独特怪物列表类型
 * @details 定义 unique_creature_list 类，用于管理独特怪物的生成状态。
 *          处理游戏中独特怪物（如玛格丽等）的关联生成逻辑。
 */

#pragma once

#include "monster-type.h"

/** 独特怪物列表
 * @details 继承自 FixedBitVector<NUM_MONSTERS>，用于跟踪哪些独特怪物已被生成。
 *          某些怪物具有变体（如 MONS_MARGERY/MONS_MAGGIE），设置其中一个时需要同时
 *          设置另一个，以确保同一游戏中不会同时出现两个变体。
 */
class unique_creature_list : public FixedBitVector<NUM_MONSTERS>
{
public:
    inline void set(unsigned int i, bool value = true) override
    {
        switch (i)
        {
        case MONS_MARGERY:
        case MONS_MAGGIE:
            FixedBitVector<NUM_MONSTERS>::set(MONS_MARGERY, value);
            FixedBitVector<NUM_MONSTERS>::set(MONS_MAGGIE, value);
            break;
        case MONS_PARGI:
        case MONS_PARGHIT:
            FixedBitVector<NUM_MONSTERS>::set(MONS_PARGI, value);
            FixedBitVector<NUM_MONSTERS>::set(MONS_PARGHIT, value);
            break;
        case MONS_JOSEPHINE:
        case MONS_JOSEPHINA:
            FixedBitVector<NUM_MONSTERS>::set(MONS_JOSEPHINE, value);
            FixedBitVector<NUM_MONSTERS>::set(MONS_JOSEPHINA, value);
            break;
        case MONS_GRUM:
        case MONS_GRUNN:
            FixedBitVector<NUM_MONSTERS>::set(MONS_GRUM, value);
            FixedBitVector<NUM_MONSTERS>::set(MONS_GRUNN, value);
            break;
        case MONS_JOSEPH:
        case MONS_WIGLAF:
            FixedBitVector<NUM_MONSTERS>::set(MONS_JOSEPH, value);
            FixedBitVector<NUM_MONSTERS>::set(MONS_WIGLAF, value);
            break;
        default:
            FixedBitVector<NUM_MONSTERS>::set(i, value);
            break;
        }
    }
};
