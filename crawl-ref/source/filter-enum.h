#pragma once
/**
 * @file filter-enum.h
 * @brief 枚举类型过滤工具函数
 * @details 提供模板函数 filter_enum，用于遍历枚举范围内的所有值，
 *          并通过谓词函数筛选出符合条件的枚举值，以 vector 形式返回。
 */

#include <vector>

using std::vector;

/**
 * 遍历枚举值范围，通过 filter 谓词筛选符合条件的枚举值。
 * @tparam Enum 枚举类型
 * @tparam Predicate 谓词函数类型，接受 Enum 值并返回 bool
 * @param max 枚举的最大值（作为遍历上限）
 * @param filter 筛选谓词
 * @return 符合条件的 Enum 值向量
 */
template <typename Enum, typename Predicate>
vector<Enum> filter_enum(Enum max, Predicate filter)
{
    vector<Enum> things;
    for (int i = 0; i < max; ++i)
    {
        const Enum thing(static_cast<Enum>(i));
        if (filter(thing))
            things.push_back(thing);
    }
    return things;
}
