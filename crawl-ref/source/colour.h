#pragma once
/**
 * @file colour.h
 * @brief 颜色系统定义与颜色计算函数
 * @details 定义了游戏中的元素颜色方案（element_type 枚举）、颜色结构体、
 *          颜色计算器基类及其派生类，以及字符串与颜色之间的转换函数。
 */

#include "tag-version.h"

struct monster_info;

/**
 * 各种元素颜色方案，用于抽象化随机颜色列表。
 * 添加新颜色时，请同时在 str_to_colour 函数中添加对应名称！
 */
enum element_type
{
    ETC_FIRE = 32,      /**< 火焰颜色（必须为首个枚举值且 > 最大颜色值） */
    ETC_FIRST = ETC_FIRE,
    ETC_ICE,            /**< 冰霜颜色 */
    ETC_EARTH,          /**< 大地颜色 */
    ETC_ELECTRICITY,    /**< 空气中的电系颜色 */
    ETC_AIR,            /**< 非电系的普通空气魔法颜色 */
    ETC_POISON,         /**< 蛇类相关颜色 */
    ETC_WATER,          /**< 仅用于元素的水系颜色 */
    ETC_MAGIC,          /**< 普通魔法效果颜色 */
    ETC_MUTAGENIC,      /**< 变形、转化、辐射效果颜色 */
    ETC_WARP,           /**< 传送及类似效果颜色 */
    ETC_ENCHANT,        /**< 魔法强化颜色 */
    ETC_HEAL,           /**< 神圣治疗（非死灵系）颜色 */
    ETC_HOLY,           /**< 善良神祇的通用效果颜色 */
    ETC_DARK,           /**< 黑暗颜色 */
    ETC_DEATH,          /**< 刺客/死灵术相关颜色 */
    ETC_UNHOLY,         /**< 恶魔学相关颜色 */
    ETC_VEHUMET,        /**< Vehumet 的特殊颜色 */
    ETC_BEOGH,          /**< Beogh 祭坛颜色 */
    ETC_CRYSTAL,        /**< 水晶颜色 */
    ETC_BLOOD,          /**< 血液颜色 */
    ETC_SMOKE,          /**< 烟雾颜色 */
    ETC_SLIME,          /**< 史莱姆颜色 */
    ETC_JEWEL,          /**< 宝石的鲜艳颜色 */
    ETC_ELVEN,          /**< 精灵织物染色 */
    ETC_DWARVEN,        /**< 矮人织物染色 */
    ETC_ORCISH,         /**< 兽人织物染色 */
    ETC_FLASH,          /**< 闪光颜色 */
    ETC_FLOOR,          /**< 区域地板颜色 */
    ETC_ROCK,           /**< 区域岩石颜色 */
    ETC_MIST,           /**< 薄雾颜色 */
    ETC_SHIMMER_BLUE,   /**< 蓝色闪烁颜色 */
    ETC_DECAY,          /**< 腐化/沼泽颜色 */
    ETC_SILVER,         /**< 银色 */
    ETC_GOLD,           /**< 金色 */
    ETC_IRON,           /**< 铁色 */
    ETC_BONE,           /**< 骨色 */
    ETC_ELVEN_BRICK,    /**< 精灵大厅墙壁颜色 */
    ETC_WAVES,          /**< 青色带规律性浅青色波浪 */
    ETC_TREE,           /**< 陆地上树木颜色 */
    ETC_RANDOM,         /**< 任意颜色（不含 BLACK） */
    ETC_VORTEX,         /**< 扭曲灰色漩涡 */
    ETC_LIQUEFIED,      /**< 黄棕涟漪效果 */
    ETC_MANGROVE,       /**< 水中树木颜色 */
    ETC_ORB_GLOW,       /**< Zot 之球的发光光晕 */
    ETC_DISJUNCTION,    /**< 分离术的光晕 */
    ETC_DITHMENOS,      /**< Dithmenos 祭坛颜色 */
    ETC_ELEMENTAL,      /**< 循环元素颜色 */
    ETC_INCARNADINE,    /**< 如生肉颜色的吸耗云 */
    ETC_FOUL_FLAME,     /**< 污秽之焰 */
    ETC_MOUNTAIN,       /**< 山地靴颜色 */
    ETC_WU_JIAN,        /**< Wu Jian 中国风颜色 */
    ETC_AWOKEN_FOREST,  /**< 被激怒的树木 */
    ETC_CANDLES,        /**< Ignis 摇曳的蜡烛颜色 */
    ETC_STEEL,          /**< 更亮的铁色 */
    ETC_GLITER,         /**< 小丑饼装饰的各种鲜艳颜色 */
    ETC_DISCO = 96,
    ETC_FIRST_LUA = ETC_DISCO, /**< Lua 颜色索引必须 < 128 */

    NUM_COLOURS
};

/** 元素颜色计算器函数指针类型：参数为元素类型和坐标，返回颜色值 */
typedef int (*element_colour_calculator)(int, const coord_def&);

/**
 * 颜色计算器基类，定义元素颜色的统一接口。
 * 支持随机颜色序列和基于位置的动态颜色计算。
 */
struct base_colour_calc
{
    base_colour_calc(element_type _type, string _name)
        : type(_type), name(_name) {}
    virtual ~base_colour_calc() {}

    element_type type; /**< 元素类型 */
    string name;       /**< 名称 */

    /**
     * 获取指定坐标的颜色。
     * @param loc 地图坐标，默认为 (0,0)
     * @param non_random 若为 true，则不返回随机颜色
     */
    virtual int get(const coord_def& loc = coord_def(),
                    bool non_random = false) const = 0;
    /**
     * 若为颜色序列，返回第 n 个颜色（取模）；否则根据玩家位置返回随机颜色。
     * @param n 颜色索引
     */
    virtual int get_nth(int n) const = 0;

protected:
    int rand_max {120}; /**< Lua 颜色函数承诺的随机范围 0-119 */
    int rand(bool non_random, coord_def pos) const; /**< 内部随机颜色生成 */
};


/**
 * 元素颜色计算器派生类，使用自定义函数计算颜色。
 * @see base_colour_calc
 */
struct element_colour_calc : public base_colour_calc
{
    element_colour_calc(element_type _type, string _name,
                        element_colour_calculator _calc)
        : base_colour_calc(_type, _name), calc(_calc) {}
    virtual ~element_colour_calc() {}

    int get(const coord_def& loc = coord_def(),
            bool non_random = false) const override;
    int get_nth(int n) const override;

protected:
    element_colour_calculator calc; /**< 自定义颜色计算函数 */
};

int str_to_colour(const string &str, int default_colour = -1,
                  bool accept_number = true, bool accept_elemental = false);
const string colour_to_str(colour_t colour, bool human_readable=false);

void init_element_colours();
void add_element_colour(base_colour_calc *colour);
colour_t random_colour();
colour_t random_uncommon_colour();
bool is_low_colour(colour_t colour) IMMUTABLE;
bool is_high_colour(colour_t colour) IMMUTABLE;
colour_t make_low_colour(colour_t colour) IMMUTABLE;
colour_t make_high_colour(colour_t colour) IMMUTABLE;
int element_colour(int element, coord_def loc, bool no_random = false);
int get_disjunct_phase(const coord_def& loc);
bool get_orb_phase(const coord_def& loc);
int dam_colour(const monster_info&);
colour_t rune_colour(int type);

/** 将 ETC_ 元素颜色替换规则应用到原始颜色值 */
unsigned real_colour(unsigned raw_colour, const coord_def& loc);

string colourize_str(string base, colour_t col);
