/**
 * @file
 * @brief 随机神器与非随机神器相关函数。
 * @details 定义神器的生成、属性管理、名称处理以及非随机神器（特殊神器）
 *          的条目结构。包含神器属性查询、随机神器创建、唯一神器状态等功能。
**/

#pragma once
#include <cstdint>
#include <string>

#include "artefact-prop-type.h"
#include "defines.h"
#include "item-prop-enum.h"
#include "unique-item-status-type.h"
#include "object-class-type.h"
#include "killer-type.h"
#include "fixedvector.h"


#define ART_PROPERTIES ARTP_NUM_PROPERTIES

#define ARTEFACT_PROPS_KEY  "artefact_props"
#define ARTEFACT_NAME_KEY   "artefact_name"
#define ARTEFACT_APPEAR_KEY "artefact_appearance"
#define FIXED_PROPS_KEY     "artefact_fixed_props"

#define EMBRACE_ARMOUR_KEY "embrace_armour"
#define VICTORY_STAT_KEY    "victory_stat"
#define VICTORY_CONDUCT_KEY "victory_conduct"

struct bolt;
struct item_def;
class actor;
class CrawlVector;
class monster;
class melee_attack;

/** 非随机神器标志位（当前为 16 位，需与 unrandart_entry.flags 匹配） */
enum unrand_flag_type
{
    UNRAND_FLAG_NONE             = 0x00,   /**< 无标志 */
    UNRAND_FLAG_SPECIAL          = 0x01,   /**< 特殊神器 */
    UNRAND_FLAG_HOLY             = 0x02,   /**< 神圣属性 */
                              // = 0x04,  // was UNRAND_FLAG_UNHOLY
    UNRAND_FLAG_EVIL             = 0x08,   /**< 邪恶属性 */
    UNRAND_FLAG_UNCLEAN          = 0x10,   /**< 不洁属性 */
    UNRAND_FLAG_CHAOTIC          = 0x20,   /**< 混沌属性 */
                              // = 0x40,  // was UNRAND_FLAG_CORPSE_VIOLATING
    UNRAND_FLAG_NOGEN            = 0x80,   /**< 不随机生成 */
                              // =0x100,  // was UNRAND_FLAG_RANDAPP
    UNRAND_FLAG_UNIDED           =0x200,   /**< 未辨识状态 */
    UNRAND_FLAG_SKIP_EGO         =0x400,   /**< 跳过普通附魔生成 */
    UNRAND_FLAG_DELETED          =0x800,   /**< 已从游戏中移除 */
};

/** 非随机神器条目定义 */
struct unrandart_entry
{
    const char *name;        /**< 神器真实名称 */
    const char *unid_name;   /**< 未辨识时的名称 */
    const char *type_name;   /**< 自定义物品类型名称 */
    const char *inscrip;     /**< 额外铭文 */
    const char *dbrand;      /**< 额外附魔描述 */
    const char *descrip;     /**< 额外能力描述 */

    int pref_max_level;      /**< 首选最大生成楼层 */

    object_class_type base_type;        /**< 基础物品类型 */
    uint8_t           sub_type;         /**< 子类型 */
    object_class_type fallback_base_type; /**< 后备基础物品类型 */
    uint8_t           fallback_sub_type;  /**< 后备子类型 */
    int               fallback_brand;     /**< 后备附魔 */
    short             plus;              /**< 增强加值 */
    short             plus2;             /**< 第二增强加值 */
    colour_t          colour;            /**< 颜色 */

    short         value;                 /**< 价值 */
    uint16_t      flags;                 /**< 标志位 */

    short prpty[ART_PROPERTIES];         /**< 神器属性数组 */

    void (*equip_func)(item_def* item, bool* show_msgs, bool unmeld);      /**< 装备时触发函数 */
    void (*unequip_func)(item_def* item, bool* show_msgs);                  /**< 卸下时触发函数 */
    void (*world_reacts_func)(item_def* item);                              /**< 世界反应函数 */
    void (*melee_effects)(item_def* item, actor* attacker,
                          actor* defender, int damage, melee_attack* atk);  /**< 近战效果 */
    void (*launch)(bolt* beam);                                             /**< 发射时触发 */
    void (*death_effects)(item_def* item, monster* mons, killer_type killer); /**< 死亡效果 */
};

/** 判断物品是否为神器 */
bool is_artefact(const item_def &item);
/** 判断物品是否为随机神器 */
bool is_random_artefact(const item_def &item);
/** 判断物品是否为非随机神器 */
bool is_unrandom_artefact(const item_def &item, int which = 0);
/** 判断物品是否为特殊非随机神器 */
bool is_special_unrandom_artefact(const item_def &item);

/** 修正神器的属性 */
void artefact_fixup_props(item_def &item);

/** 获取唯一物品状态 */
unique_item_status_type get_unique_item_status(int unrand_index);
/** 设置唯一物品状态 */
void set_unique_item_status(const item_def& item,
                            unique_item_status_type status);

/** 获取神器的基础名称 */
string get_artefact_base_name(const item_def &item, bool terse = false);
/** 获取神器名称（可强制以已辨识形式返回） */
string get_artefact_name(const item_def &item, bool force_known = false);

/** 设置神器名称 */
void set_artefact_name(item_def &item, const string &name);

/** 生成神器名称（可选择外观模式） */
string make_artefact_name(const item_def &item, bool appearance = false);
/** 替换名称中的部件 */
string replace_name_parts(const string &name_in, const item_def& item);

/** 查找合适的非随机神器 */
int find_okay_unrandart(uint8_t aclass, uint8_t atype, int item_level,
                        bool in_abyss);

/** 神器属性向量类型（ART_PROPERTIES 个整数） */
typedef FixedVector< int, ART_PROPERTIES >  artefact_properties_t;

/** 获取神器的已辨识描述属性 */
void artefact_desc_properties(const item_def         &item,
                              artefact_properties_t  &proprt);

/** 获取神器的所有属性 */
void artefact_properties(const item_def &item,
                              artefact_properties_t  &proprt);
/** 填充护甲类型的内在神器属性 */
void populate_armour_intrinsic_artps(const armour_type arm,
                                     artefact_properties_t &proprt);

/** 查询神器的单个属性值 */
int artefact_property(const item_def &item, artefact_prop_type prop);

/** 将物品制作为随机神器 */
bool make_item_randart(item_def &item, bool ignore_mundane = false);
/** 制作 Ashenzari 神随机神器 */
void make_ashenzari_randart(item_def &item);
/** 将物品制作为指定的非随机神器 */
bool make_item_unrandart(item_def &item, int unrand_index);
/** 设置非随机神器（创建时触发） */
void setup_unrandart(item_def &item, bool creating = true);

/** 填充小工具的属性 */
void fill_gizmo_properties(CrawlVector& gizmos);

/** 判断神器是否为不良属性组合 */
bool randart_is_bad(const item_def &item);
bool randart_is_bad(const item_def &item, artefact_properties_t &proprt);

/** 查找非随机神器的索引 */
int find_unrandart_index(const item_def& artefact);

/** 根据索引获取非随机神器条目 */
const unrandart_entry* get_unrand_entry(int unrand_index);

/** 设置神器的特定属性值 */
void artefact_set_property(item_def           &item,
                           artefact_prop_type  prop,
                           int                 val);

/** 神器属性值的类型枚举 */
enum artefact_value_type
{
    ARTP_VAL_BOOL,  /**< 布尔值（如 Fly） */
    ARTP_VAL_POS,   /**< 正整数（如 x% 概率激怒） */
    ARTP_VAL_BRAND, /**< 附魔类型（如火焰、重型），见 \ref brand_type */
    ARTP_VAL_ANY,   /**< 整数值（如 dex-4, AC+4, SH+8） */
};
/** 获取神器属性值的类型 */
artefact_value_type artp_value_type(artefact_prop_type prop);
/** 检查神器属性的值是否有效 */
bool artp_value_is_valid(artefact_prop_type prop, int value);

/** 获取神器属性的名称 */
const char *artp_name(artefact_prop_type prop);
/** 通过名称查找神器属性类型 */
artefact_prop_type artp_type_from_name(const string &name);
/** 判断该神器属性是否可能有益 */
bool artp_potentially_good(artefact_prop_type prop);
/** 判断该神器属性是否可能有害 */
bool artp_potentially_bad(artefact_prop_type prop);
/** 将护甲附魔类型转换为神器属性类型 */
artefact_prop_type ego_to_artprop(special_armour_type type);

/** 通过名称获取非随机神器编号 */
int get_unrandart_num(const char *name);
/** 通过精确名称查找现有的非随机神器 */
int extant_unrandart_by_exact_name(string name);

/** 非随机神器世界反应 */
void unrand_reacts();
/** 非随机神器的死亡效果 */
void unrand_death_effects(monster* mons, killer_type killer);

/** 该物品类型能否成为神器 */
bool item_type_can_be_artefact(object_class_type typ);

/** 检查固定属性是否正常 */
bool are_fixed_props_ok(item_def& item);
