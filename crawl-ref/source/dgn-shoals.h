/**
 * @file dgn-shoals.h
 * @brief 浅滩（Shoals）楼层生成与潮汐系统
 * @details 提供浅滩楼层的建筑、植物生成、连接性检查以及潮汐相关功能。
 *          浅滩楼层具有独特的潮汐机制，水位会随时间变化。
 */

#pragma once

/** @brief 构建浅滩楼层 */
void dgn_build_shoals_level();
/** @brief 生成浅滩植被 */
void dgn_shoals_generate_flora();
/**
 * @brief 连接浅滩中的指定点
 * @param point 要连接的点坐标
 * @return 是否成功连接
 */
bool dgn_shoals_connect_point(const coord_def &point);
/** @brief 浅滩楼层后处理 */
void shoals_postprocess_level();
/**
 * @brief 应用潮汐效果
 * @param turns_elapsed 经过的回合数
 * @param force 是否强制更新潮汐
 */
void shoals_apply_tides(int turns_elapsed, bool force);
/**
 * @brief 释放潮汐（由怪物呼叫者触发）
 * @param caller 触发释放的怪物
 */
void shoals_release_tide(monster* caller);

#ifdef WIZARD
/** @brief （调试模式）修改潮汐 */
void wizard_mod_tide();
#endif
