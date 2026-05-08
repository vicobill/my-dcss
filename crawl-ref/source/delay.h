/**
 * @file delay.h
 * @brief 多回合动作处理功能
 * @details 定义游戏中的延时（多回合动作）系统，包括中断阻止、活动中断数据、
 *          以及各类延时类（装备、学习法术、穿墙、上下楼梯、跑步、休息、旅行、
 *          变形等）。每个延时代表一个需要多个回合才能完成的动作。
 */

#pragma once

#include <vector>

#include "activity-interrupt-type.h"
#include "command-type.h"
#include "enum.h"
#include "equipment-slot.h"
#include "item-prop-enum.h"
#include "mpr.h"
#include "operation-types.h"
#include "seen-context-type.h"
#include "transformation.h"

using std::vector;

/**
 * @brief 中断阻止类
 * @details 通过 RAII 机制在作用域内阻止活动中断的发生。
 *          构造时增加阻止计数，析构时减少计数。
 */
class interrupt_block
{
public:
    /**
     * @param block 是否启用阻止
     */
    interrupt_block(bool block = true) {
        m_block = block;
        if (block)
            ++interrupts_blocked;
    }
    ~interrupt_block() {
        if (m_block)
            --interrupts_blocked;
    }

    /** @brief 检查当前是否处于中断阻止状态 */
    static bool blocked() { return interrupts_blocked > 0; }
private:
    bool m_block;                   /**< 是否阻止中断 */
    static int interrupts_blocked;  /**< 全局中断阻止计数 */
};

class monster;
struct ait_hp_loss;

/** @brief 活动中断负载类型枚举 */
enum class ai_payload
{
    none,            /**< 无负载 */
    int_payload,     /**< 整数负载 */
    string_payload,  /**< 字符串负载 */
    monster,         /**< 怪物指针负载 */
    hp_loss,         /**< 生命值损失负载 */
};

/**
 * @brief 活动中断数据结构体
 * @details 存储活动中断相关的数据，使用联合体存储多种类型的负载数据。
 */
struct activity_interrupt_data
{
    ai_payload apt;             /**< 负载类型 */
    union
    {
        const char* string_data;        /**< 字符串类型负载 */
        const int*  int_data;           /**< 整数类型负载 */
        const ait_hp_loss* ait_hp_loss_data; /**< 生命值损失类型负载 */
        monster* mons_data;             /**< 怪物指针类型负载 */
        nullptr_t no_data;              /**< 空负载 */
    };

    seen_context_type context; /**< 场景上下文 */

    /** @brief 默认构造：无负载，无上下文 */
    activity_interrupt_data()
        : apt(ai_payload::none), no_data(nullptr), context(SC_NONE)
    {
    }
    /** @brief 从整数指针构造 */
    activity_interrupt_data(const int *i)
        : apt(ai_payload::int_payload), int_data(i), context(SC_NONE)
    {
    }
    /** @brief 从 C 字符串构造 */
    activity_interrupt_data(const char *s)
        : apt(ai_payload::string_payload), string_data(s), context(SC_NONE)
    {
    }
    /** @brief 从 string 构造 */
    activity_interrupt_data(const string &s)
        : apt(ai_payload::string_payload), string_data(s.c_str()),
          context(SC_NONE)
    {
    }
    /**
     * @brief 从怪物指针和场景上下文构造
     * @param m 怪物指针
     * @param ctx 场景上下文
     */
    activity_interrupt_data(monster* m, seen_context_type ctx = SC_NONE)
        : apt(ai_payload::monster), mons_data(m), context(ctx)
    {
    }
    /** @brief 从 HP 损失数据构造 */
    activity_interrupt_data(const ait_hp_loss *ahl)
        : apt(ai_payload::hp_loss), ait_hp_loss_data(ahl), context(SC_NONE)
    {
    }
};

/**
 * @brief 生命值损失数据结构体
 * @details 用于存储生物所受伤害的信息，包括损失的生命值和伤害类型。
 */
struct ait_hp_loss
{
    int hp;         /**< 损失的生命值 */
    int hurt_type;   /**< 伤害类型（如 KILLED_BY_POISON 等） */

    /** @param _hp 损失的生命值 @param _ht 伤害类型 */
    ait_hp_loss(int _hp, int _ht) : hp(_hp), hurt_type(_ht) { }
};

/**
 * @brief 延时动作基类
 * @details 所有多回合动作的基类。提供统一的接口：start/tick/finish 生命周期，
 *          以及中断处理和状态查询功能。
 */
class Delay
{
    /**
     * 如果 `started` 尚未为 true，则在第一个 tick 前执行此方法。
     */
    virtual void start()
    { }

    /**
     * 在 tick() 之前执行；如果返回 true，则延迟被从队列中弹出，
     * 并且 handle() 提前返回。
     */
    virtual bool invalidated()
    {
        return false;
    }

    /**
     * 每个回合执行一次（包括第一回合），但如果已结束则不执行。
     */
    virtual void tick()
    { }

    /**
     * 如果延时已经结束，则执行此方法替代 tick()，包含延时的实际效果。
     */
    virtual void finish()
    {
        mpr("你完成了一个有 bug 的动作。");
    }
protected:
    bool started = false; /**< 是否已开始 */
public:
    int duration; /**< 延时持续回合数 */

    /**
     * @param dur 持续回合数
     */
    Delay(int dur) : duration{dur}
    { }

    virtual ~Delay() = default;

    /**
     * @brief 是否为运行中延时（跑步/休息/旅行）
     * @details 跑步类延时每回合移动/休息，不依赖 duration 本身。
     * @return 是否跑步延时
     */
    virtual bool is_run() const
    {
        return false;
    }

    /**
     * @brief 是否为会移动玩家的延时
     * @details 这类延时通常不可中断，但会被传送中断。不一定涉及楼梯。
     * @return 是否移动延时
     */
    virtual bool is_relocation() const
    {
        return is_stairs();
    }

    /**
     * @brief 是否涉及上下楼梯
     * @return 是否楼梯延时
     */
    virtual bool is_stairs() const
    {
        return false;
    }

    /** @brief 是否为休息延时 */
    virtual bool is_resting() const
    {
        return false;
    }

    /**
     * @brief 是否允许在延时期间饥饿时自动进食
     */
    virtual bool want_autoeat() const
    {
        return false;
    }

    /** @brief 是否为宏延时 */
    virtual bool is_macro() const
    {
        return false;
    }

    /**
     * @brief 此延时是否可以作为其他延时的父延时
     * @details 如果返回 true，新延时将被推入此延时的前面，
     *          而不是队列末尾。
     */
    virtual bool is_parent() const
    {
        return false;
    }

    /** @brief 每回合调用，处理延时逻辑 */
    virtual void handle();

    /**
     * @brief 当 stop_delay 被调用时，在延时队列前端执行此方法
     * @param force 是否强制中断
     * @return 是否弹出该延时
     */
    virtual bool try_interrupt(bool /*force*/)
    {
        // 默认：一旦开始，延迟不可中断。
        return false;
    }

    /**
     * @brief 检查延时是否正在使用指定的物品
     * @param item 要检查的物品
     * @return 是否正在使用
     */
    virtual bool is_being_used(const item_def& /*item*/) const
    {
        return false;
    }

    /**
     * @brief 获取延时名称
     * @details 用于调试和 interrupt_ 选项系列。
     * @return 名称字符串
     */
    virtual const char* name() const = 0;
};

/**
 * @brief 装备穿戴延时类
 * @details 处理玩家穿戴装备的多回合动作。
 */
class EquipOnDelay : public Delay
{
    item_def& equip;        /**< 要穿戴的物品 */
    equipment_slot slot;    /**< 装备槽位 */
    bool was_prompted = false; /**< 是否已提示 */

    void start() override;

    void tick() override
    {
        mprf(MSGCH_MULTITURN_ACTION, "你继续%s%s。",
             get_verb(), equip.name(DESC_YOUR).c_str());
    }

    bool invalidated() override;

    void finish() override;
public:
    /**
     * @param dur 持续回合数
     * @param item 要穿戴的物品
     * @param _slot 目标槽位
     */
    EquipOnDelay(int dur, item_def& item, equipment_slot _slot) :
                 Delay(dur), equip(item), slot(_slot)
    { }

    bool try_interrupt(bool force = false) override;

    const char* name() const override
    {
        return "equip_on";
    }

    bool is_being_used(const item_def& item) const override
    {
        return &item == &equip;
    }
private:
    /** @brief 获取动作动词 */
    const char* get_verb();
};

/**
 * @brief 装备卸下延时类
 * @details 处理玩家卸下装备的多回合动作。
 */
class EquipOffDelay : public Delay
{
    item_def& equip;        /**< 要卸下的物品 */
    bool was_prompted = false; /**< 是否已提示 */

    void start() override;

    void tick() override
    {
        mprf(MSGCH_MULTITURN_ACTION, "你继续%s%s。",
             get_verb(), equip.name(DESC_YOUR).c_str());
    }

    bool invalidated() override;

    void finish() override;
public:
    /**
     * @param dur 持续回合数
     * @param item 要卸下的物品
     */
    EquipOffDelay(int dur, item_def& item) :
                   Delay(dur), equip(item)
    { }

    bool try_interrupt(bool force = false) override;

    const char* name() const override
    {
        return "equip_off";
    }

    bool is_being_used(const item_def& item) const override
    {
        return &item == &equip;
    }
private:
    /** @brief 获取动作动词 */
    const char* get_verb();
};

/**
 * @brief 记忆法术延时类
 * @details 处理玩家记忆法术的多回合动作。
 */
class MemoriseDelay : public Delay
{
    void start() override;

    void tick() override
    {
        mprf(MSGCH_MULTITURN_ACTION, "你继续记忆法术。");
    }

    void finish() override;
public:
    spell_type spell; /**< 要记忆的法术 */

    /**
     * @param dur 持续回合数
     * @param sp 法术类型
     */
    MemoriseDelay(int dur, spell_type sp) :
                  Delay(dur), spell{sp}
    { }

    bool try_interrupt(bool /*force*/) override;

    const char* name() const override
    {
        return "memorise";
    }
};

/**
 * @brief 穿墙延时类
 * @details 处理玩家使用穿墙术穿越墙壁的多回合动作。
 */
class PasswallDelay : public Delay
{
    coord_def dest; /**< 目标位置 */

    void start() override;

    void tick() override
    {
        mprf(MSGCH_MULTITURN_ACTION, "你继续在岩石中冥想。");
    }

    void finish() override;
public:
    /**
     * @param dur 持续回合数
     * @param pos 目标坐标
     */
    PasswallDelay(int dur, coord_def pos) :
                  Delay(dur), dest{pos}
    { }

    bool try_interrupt(bool /*force*/) override;

    bool is_relocation() const override
    {
        return true;
    }

    const char* name() const override
    {
        return "passwall";
    }
};

/**
 * @brief 丢弃物品延时类
 * @details 处理玩家丢弃单件物品的多回合动作。
 */
class DropItemDelay : public Delay
{
    item_def& item; /**< 要丢弃的物品 */

    void tick() override;

    void finish() override;
public:
    /**
     * @param dur 持续回合数
     * @param it 要丢弃的物品
     */
    DropItemDelay(int dur, item_def& it) :
                  Delay(dur), item(it)
    { }

    const char* name() const override
    {
        return "drop_item";
    }

    bool is_being_used(const item_def& item_) const override
    {
        return &item_ == &item;
    }
};

struct SelItem;
/**
 * @brief 批量丢弃物品延时类
 * @details 处理玩家一次丢弃多个物品的多回合动作。
 */
class MultidropDelay : public Delay
{
    vector<SelItem>& items; /**< 要丢弃的物品列表 */

    bool invalidated() override;
    void tick() override;
public:
    /**
     * @param dur 持续回合数
     * @param vec 物品选择列表
     */
    MultidropDelay(int dur, vector<SelItem>& vec) :
                  Delay(dur), items(vec)
    { }

    bool try_interrupt(bool /*force*/) override;

    const char* name() const override
    {
        return "multidrop";
    }

    bool is_parent() const override
    {
        // 可以生成 drop_item 子延时
        return true;
    }
};

/**
 * @brief 上楼梯延时类
 */
class AscendingStairsDelay : public Delay
{
    void finish() override;
public:
    AscendingStairsDelay(int dur) : Delay(dur)
    { }

    bool try_interrupt(bool /*force*/) override;

    bool is_stairs() const override
    {
        return true;
    }

    const char* name() const override
    {
        return "ascending_stairs";
    }
};

/**
 * @brief 下楼梯延时类
 */
class DescendingStairsDelay : public Delay
{
    void finish() override;
public:
    DescendingStairsDelay(int dur) : Delay(dur)
    { }

    bool try_interrupt(bool /*force*/) override;

    bool is_stairs() const override
    {
        return true;
    }

    const char* name() const override
    {
        return "descending_stairs";
    }
};

// 跑步延时（跑步、旅行、休息）具有一些其他延时没有的通用代码。
/**
 * @brief 跑步延时基类
 * @details 为跑步、旅行和休息提供通用行为。
 */
class BaseRunDelay : public Delay
{
    void handle() override;

    /** @brief 是否需要移动 */
    virtual bool want_move() const = 0;
    /** @brief 是否需要清除消息 */
    virtual bool want_clear_messages() const = 0;
    /** @brief 移动命令 */
    virtual command_type move_cmd() const = 0;

protected:
    bool unsafe_once = false; /**< 是否仅在安全时移动一次 */

public:
    bool is_run() const override
    {
        return true;
    }

    bool is_parent() const override
    {
        // 跨层旅行可以触发上下楼梯延时。
        // 此外，旅行/休息可以自动进食。
        return true;
    }

    bool try_interrupt(bool /*force*/) override;

    BaseRunDelay() : Delay(1)
    { }
};

/**
 * @brief 跑步延时类
 */
class RunDelay : public BaseRunDelay
{
    bool want_move() const override
    {
        return true;
    }

    bool want_clear_messages() const override
    {
        return true;
    }

    command_type move_cmd() const override;
public:
    RunDelay() : BaseRunDelay()
    { }

    const char* name() const override
    {
        return "run";
    }
};

/**
 * @brief 休息延时类
 */
class RestDelay : public BaseRunDelay
{
    bool want_move() const override
    {
        return false;
    }

    bool want_autoeat() const override
    {
        return true;
    }

    bool want_clear_messages() const override
    {
        return false;
    }

    command_type move_cmd() const override;
public:
    RestDelay() : BaseRunDelay()
    { }

    bool is_resting() const override
    {
        return true;
    }

    const char* name() const override
    {
        return "rest";
    }
};

/**
 * @brief 旅行延时类
 */
class TravelDelay : public BaseRunDelay
{
    bool want_move() const override
    {
        return true;
    }

    bool want_autoeat() const override
    {
        return true;
    }

    bool want_clear_messages() const override
    {
        return true;
    }

    command_type move_cmd() const override;
public:
    /**
     * @param unsafe 是否允许不安全移动
     */
    TravelDelay(bool unsafe) : BaseRunDelay()
    {
        unsafe_once = unsafe;
    }

    const char* name() const override
    {
        return "travel";
    }
};

/**
 * @brief 宏延时类
 * @details 处理 Lua 宏执行过程中的延时操作。
 */
class MacroDelay : public Delay
{
    void handle() override;
public:
    MacroDelay() : Delay(1)
    { }

    bool try_interrupt(bool /*force*/) override;

    bool is_parent() const override
    {
        // Lua 宏理论上可以执行其他任何延时（包括旅行）；
        // 但在实践中旅行仍然假设没有父延时存在。
        return true;
    }

    bool is_macro() const override
    {
        return true;
    }

    const char* name() const override
    {
        //XXX: 与 _userdef_interrupt_activity 中的比较有关
        return "macro";
    }
};

/**
 * @brief 宏按键处理延时类
 */
class MacroProcessKeyDelay : public Delay
{
public:
    MacroProcessKeyDelay() : Delay(1)
    { }

    void handle() override
    {
        // 如果 Lua 宏希望让爬虫正常处理按键，则提前退出。
        return;
    }

    const char* name() const override
    {
        return "macro_process_key";
    }
};

/**
 * @brief 自行挖掘竖井延时类
 */
class ShaftSelfDelay : public Delay
{
    void start() override;

    void tick() override
    {
        mprf(MSGCH_MULTITURN_ACTION, "你继续挖掘竖井。");
    }

    void finish() override;
public:
    ShaftSelfDelay(int dur) : Delay(dur)
    { }

    bool try_interrupt(bool /*force*/) override;

    bool is_relocation() const override
    {
        return true;
    }

    const char* name() const override
    {
        return "shaft_self";
    }
};

/**
 * @brief 变形延时类
 * @details 处理玩家使用护符变形的多回合动作。
 */
class TransformDelay : public Delay
{
    transformation form;            /**< 目标形态 */
    const item_def *talisman;       /**< 使用的护符 */

    bool was_prompted = false;      /**< 是否已提示 */

    void start() override;
    void tick() override;
    bool invalidated() override;
    void finish() override;
public:
    /**
     * @param f 目标形态
     * @param t 护符指针
     */
    TransformDelay(transformation f, const item_def *t) :
                   Delay(3), form(f), talisman(t)
    { }

    bool try_interrupt(bool force = false) override;

    const char* name() const override
    {
        return "transform";
    }
};

/**
 * @brief 灌注仆从延时类
 * @details 处理为法术仆从灌注魔力的多回合动作。
 */
class ImbueDelay : public Delay
{
    bool was_prompted = false;  /**< 是否已提示 */

    void start() override;

    void tick() override
    {
        mprf(MSGCH_MULTITURN_ACTION, "你继续灌注你的仆从。");
    }

    void finish() override;
public:
    /**
     * @param dur 持续回合数
     * @param _spell 灌注的法术
     */
    ImbueDelay(int dur, spell_type _spell) : Delay(dur), spell(_spell)
    { }

    bool try_interrupt(bool force = false) override;

    const char* name() const override
    {
        return "imbue_servitor";
    }

private:
    spell_type spell; /**< 灌注的法术 */
};

/**
 * @brief 铭刻武器延时类
 */
class ImprintDelay : public Delay
{
    void start() override;

    void tick() override
    {
        mprf(MSGCH_MULTITURN_ACTION, "你继续铭刻。");
    }

    void finish() override;
public:
    /**
     * @param dur 持续回合数
     * @param _weapon 要铭刻的武器
     */
    ImprintDelay(int dur, const item_def& _weapon) : Delay(dur), wpn(_weapon)
    { }

    bool try_interrupt(bool force = false) override;

    const char* name() const override
    {
        return "imprint_weapon";
    }

private:
    item_def wpn; /**< 要铭刻的武器 */
};


/** @brief 将延时推入队列 */
void push_delay(shared_ptr<Delay> delay);

/**
 * @brief 创建并启动一个延时
 * @tparam T 延时类型
 * @tparam Args 构造参数类型
 * @param args 构造参数
 * @return 创建的延时共享指针
 */
template<typename T, typename... Args>
shared_ptr<Delay> start_delay(Args&&... args)
{
    auto delay = make_shared<T>(std::forward<Args>(args)...);
    push_delay(delay);
    return delay;
}

/**
 * @brief 停止当前延时
 * @param stop_stair_travel 是否停止楼梯旅行
 * @param force 是否强制中断
 */
void stop_delay(bool stop_stair_travel = false, bool force = false);
/** @brief 检查玩家是否处于延时状态 */
bool you_are_delayed();
/** @brief 获取当前正在执行的延时 */
shared_ptr<Delay> current_delay();
/** @brief 处理当前延时的 tick */
void handle_delay();

/** @brief 检查玩家是否正在执行楼梯延时 */
bool player_stair_delay();
/**
 * @brief 检查玩家是否正在学习法术
 * @param spell 法术类型，-1 表示任意
 */
bool already_learning_spell(int spell = -1);

/** @brief 清除宏按键处理延时 */
void clear_macro_process_key_delay();

/** @brief 从字符串获取活动中断类型 */
activity_interrupt get_activity_interrupt(const string &);

/** @brief 运行宏 */
void run_macro(const char *macroname = nullptr);

/** @brief 自动切换自动拾取状态 */
void autotoggle_autopickup(bool off);

/**
 * @brief 中断当前活动
 * @param ai 中断类型
 * @param a 中断数据
 * @return 是否成功中断
 */
bool interrupt_activity(activity_interrupt ai,
                        const activity_interrupt_data &a
                            = activity_interrupt_data());

/**
 * @brief 怪物中断消息处理
 * @param ai 中断类型
 * @param at 中断数据
 */
void monster_interrupt_message(activity_interrupt ai, const activity_interrupt_data &at);
