/**
 * @file
 * @brief 区域效果系统。
 * @details 定义游戏中的区域效果类型（圣所、沉默、光环、液化等）
 *          及相关操作函数，处理区域效果中心的注册、移动和查询。
 */

#pragma once

#include "tag-version.h"

/** 区域效果中心类型 */
enum class area_centre_type
{
    none,           /**< 无效果 */
    sanctuary,      /**< 圣所（安全区域） */
    silence,        /**< 沉默区域 */
    halo,           /**< 神圣光环 */
    liquid,         /**< 液化地面 */
    orb,            /**< 奥伯之光 */
    umbra,          /**< 暗影 */
    quad,           /**< 四倍伤害 */
    disjunction,    /**< 结界断裂 */
#if TAG_MAJOR_VERSION == 34
    hot,            /**< 灼热区域 */
#endif
};

/** 使区域网格缓存失效 */
void invalidate_agrid(bool recheck_new = false);

class actor;
/** 当实体移动时更新区域效果信息 */
void areas_actor_moved(const actor* act, const coord_def& oldpos);

/** 创建圣所（安全区域） */
void create_sanctuary(const coord_def& center, int time);
/** 移除圣所 */
bool remove_sanctuary();
/** 缩小圣所半径 */
void decrease_sanctuary_radius();
/** 圣所是否存在 */
bool sanctuary_exists();

/** 根据持续时长计算缩小的范围效果半径 */
int shrinking_aoe_range(int dur);

/** 查找指定位置的效果中心 */
coord_def find_centre_for(const coord_def& f,
                          area_centre_type at = area_centre_type::none);

/** 指定位置是否处于沉默区域中 */
bool silenced(const coord_def& p);

/** 指定点是否位于光环内 */
bool haloed(const coord_def& p);

/**
 * 指定位置的地面是否已液化。
 * @param ledas_only 如果为 true，仅当由 Leda 液化术引起时返回 true。
 */
bool liquefied(const coord_def& p, bool ledas_only = false);

/** 指定位置是否被奥伯之光点亮 */
bool orb_haloed(const coord_def& p);

/** 指定位置是否处于四倍伤害加成下 */
bool quad_haloed(const coord_def& p);

/** 指定位置是否受结界断裂效果影响 */
bool disjunction_haloed(const coord_def& p);

/** 指定位置是否被暗影笼罩 */
bool umbraed(const coord_def& p);

#if TAG_MAJOR_VERSION == 34
/** 指定区域是否灼热 */
bool heated(const coord_def& p);
#endif
