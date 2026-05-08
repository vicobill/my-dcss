/** @file feature.h
 * @brief 地形特征定义与属性
 * @details 定义地形特征标志（feature_flag_type）和特征定义结构（feature_def），
 *          管理游戏中各地形块（feature）的显示属性和行为属性。
 */

#pragma once

#include "dungeon-char-type.h"
#include "dungeon-feature-type.h"
#include "map-feature.h"
#include "show.h"

/** 地形特征标志类型
 * @details 用于描述地形特征的各种属性。每个特征可能具有多个属性。
 */
enum feature_flag_type
{
    FFT_NONE          = 0,                /**< 无特殊标志 */
    FFT_NOTABLE       = 1<< 0,            /**< 应在地城总览中记录 */
    FFT_EXAMINE_HINT  = 1<< 1,            /**< 可提供"检查此处"提示 */
    FFT_OPAQUE        = 1<< 2,            /**< 是否阻挡视线（LOS） */
    FFT_WALL          = 1<< 3,            /**< 是否为墙壁 */
    FFT_SOLID         = 1<< 4,            /**< 是否阻挡投射物/正常移动 */
    FFT_TRAP          = 1<< 5,            /**< 是否为陷阱 */
};

/** 地形特征定义
 * @details 定义地形特征的全部属性，包括名称、显示符号、颜色和标志。
 *          用于地城地图的绘制和交互系统。
 */
struct feature_def
{
    dungeon_feature_type feat;              /**< 地形特征类型 */
    const char*          name;              /**< 地形特征名称 */
    const char*          vaultname;         /**< 用于 KFEAT 和 &( 命令的地图模板名称 */
    dungeon_char_type    dchar;             /**< 显示符号 */
    dungeon_char_type    magic_dchar;       /**< 魔法地图探测时显示的符号 */
    colour_t             dcolour;           /**< 视线（LoS）内的正常颜色 */
    colour_t             unseen_dcolour;    /**< 视线外且未见过时的颜色 */
    colour_t             seen_dcolour;      /**< 视线外但 env.map_knowledge().seen() 为真时的颜色 */
    colour_t             em_dcolour;        /**< 视线内的高亮颜色 */
    colour_t             seen_em_dcolour;   /**< 视线外的高亮颜色 */
    unsigned             flags;             /**< 特征标志（feature_flag_type 组合） */
    map_feature          minimap;           /**< 小地图分类 */

    feature_def(
        dungeon_feature_type feat_ = DNGN_UNSEEN,
        const char *name_ = "", const char *vaultname_ = "",
        dungeon_char_type dchar_ = NUM_DCHAR_TYPES,
        dungeon_char_type magic_dchar_ = NUM_DCHAR_TYPES,
        colour_t dcolour_ = BLACK, colour_t unseen_dcolour_ = DARKGREY,
        colour_t seen_dcolour_ = BLACK, colour_t em_dcolour_ = BLACK,
        colour_t seen_em_dcolour_ = BLACK, unsigned flags_ = FFT_NONE,
        map_feature minimap_ = MF_UNSEEN) :
        feat{feat_}, name{name_}, vaultname{vaultname_}, dchar{dchar_},
        magic_dchar{magic_dchar_}, dcolour{dcolour_}, unseen_dcolour{unseen_dcolour_},
        seen_dcolour{seen_dcolour_}, em_dcolour{em_dcolour_},
        seen_em_dcolour{seen_em_dcolour_}, flags{flags_}, minimap{minimap_}
    {}

    bool is_notable() const { return flags & FFT_NOTABLE; }
    char32_t symbol() const;
    char32_t magic_symbol() const;
    colour_t colour() const;
    colour_t unseen_colour() const;
    colour_t seen_colour() const;
    colour_t em_colour() const;
    colour_t seen_em_colour() const;
};

void init_show_table();

const feature_def &get_feature_def(show_type object);
const feature_def &get_feature_def(dungeon_feature_type feat);
bool is_valid_feature_type(dungeon_feature_type feat);

static inline bool is_notable_terrain(dungeon_feature_type ftype)
{
    return get_feature_def(ftype).is_notable();
}

dungeon_feature_type magic_map_base_feat(dungeon_feature_type feat);
