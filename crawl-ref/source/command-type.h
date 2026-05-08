#pragma once

/**
 * @file command-type.h
 * @brief 命令类型枚举
 * @details 定义游戏中所有玩家可执行的命令类型。这些命令涵盖：
 *          - 基础移动（移动、奔跑、安全移动）
 *          - 交互操作（开门、拾取、丢弃、使用物品）
 *          - 战斗动作（攻击、射击、施法）
 *          - 界面操作（菜单、地图、状态显示）
 *          - 目标系统（瞄准、选择目标）
 *          - 特殊功能（宏定义、游戏保存）
 *
 *          每个命令都有一个唯一的ID，用于按键绑定和命令处理。
 */
enum command_type
{
    CMD_NO_CMD = 2000,                 /**< 无命令（空命令） */
    CMD_NO_CMD_DEFAULT,                /**< 默认无命令，用于将按键绑定到CMD_NO_CMD */
    CMD_MOVE_LEFT,                      /**< 向左移动 */
    CMD_MOVE_DOWN,                      /**< 向下移动 */
    CMD_MOVE_UP,                        /**< 向上移动 */
    CMD_MOVE_RIGHT,                     /**< 向右移动 */
    CMD_MOVE_UP_LEFT,                   /**< 向左上移动 */
    CMD_MOVE_DOWN_LEFT,                 /**< 向左下移动 */
    CMD_MOVE_UP_RIGHT,                  /**< 向右上移动 */
    CMD_MOVE_DOWN_RIGHT,                /**< 向右下移动 */
    CMD_RUN_LEFT,                       /**< 向左奔跑（持续移动） */
    CMD_RUN_DOWN,                       /**< 向下奔跑 */
    CMD_RUN_UP,                         /**< 向上奔跑 */
    CMD_RUN_RIGHT,                      /**< 向右奔跑 */
    CMD_RUN_UP_LEFT,                    /**< 向左上奔跑 */
    CMD_RUN_DOWN_LEFT,                  /**< 向左下奔跑 */
    CMD_RUN_UP_RIGHT,                   /**< 向右上奔跑 */
    CMD_RUN_DOWN_RIGHT,                 /**< 向右下奔跑 */
    CMD_SAFE_WAIT,                      /**< 安全等待（不触发陷阱） */
    CMD_SAFE_MOVE_LEFT,                 /**< 安全向左移动（避开危险） */
    CMD_SAFE_MOVE_DOWN,                 /**< 安全向下移动 */
    CMD_SAFE_MOVE_UP,                   /**< 安全向上移动 */
    CMD_SAFE_MOVE_RIGHT,                /**< 安全向右移动 */
    CMD_SAFE_MOVE_UP_LEFT,              /**< 安全向左上移动 */
    CMD_SAFE_MOVE_DOWN_LEFT,            /**< 安全向左下移动 */
    CMD_SAFE_MOVE_UP_RIGHT,             /**< 安全向右上移动 */
    CMD_SAFE_MOVE_DOWN_RIGHT,           /**< 安全向右下移动 */
    CMD_ATTACK_LEFT,                    /**< 向左攻击 */
    CMD_ATTACK_DOWN,                    /**< 向下攻击 */
    CMD_ATTACK_UP,                      /**< 向上攻击 */
    CMD_ATTACK_RIGHT,                   /**< 向右攻击 */
    CMD_ATTACK_UP_LEFT,                 /**< 向左上攻击 */
    CMD_ATTACK_DOWN_LEFT,               /**< 向左下攻击 */
    CMD_ATTACK_UP_RIGHT,                /**< 向右上攻击 */
    CMD_ATTACK_DOWN_RIGHT,              /**< 向右下攻击 */
    CMD_PRIMARY_ATTACK,                 /**< 主要攻击（使用主要武器） */
    CMD_OPEN_DOOR,                      /**< 开门 */
    CMD_CLOSE_DOOR_LEFT,                /**< 向左关门 */
    CMD_CLOSE_DOOR_DOWN,                /**< 向下关门 */
    CMD_CLOSE_DOOR_UP,                  /**< 向上关门 */
    CMD_CLOSE_DOOR_RIGHT,               /**< 向右关门 */
    CMD_CLOSE_DOOR_UP_LEFT,             /**< 向左上关门 */
    CMD_CLOSE_DOOR_DOWN_LEFT,           /**< 向左下关门 */
    CMD_CLOSE_DOOR_UP_RIGHT,            /**< 向右上关门 */
    CMD_CLOSE_DOOR_DOWN_RIGHT,          /**< 向右下关门 */
    CMD_CLOSE_DOOR,                     /**< 关门（自动方向） */
    CMD_REST,                           /**< 休息（恢复生命值和魔法值） */
    CMD_GO_UPSTAIRS,                    /**< 上楼梯 */
    CMD_GO_DOWNSTAIRS,                  /**< 下楼梯 */
    CMD_TOGGLE_AUTOPICKUP,               /**< 切换自动拾取开关 */
    CMD_TOGGLE_SOUND,                   /**< 切换声音开关 */
    CMD_PICKUP,                         /**< 拾取物品 */
    CMD_PICKUP_QUANTITY,                /**< 拾取指定数量物品 */
    CMD_DROP,                           /**< 丢弃物品 */
    CMD_DROP_LAST,                      /**< 丢弃上次操作的物品 */
    CMD_INSPECT_FLOOR,                  /**< 检查地面物品 */
    CMD_SHOW_TERRAIN,                   /**< 显示地形 */
    CMD_FULL_VIEW,                      /**< 全视图（显示周围区域） */
    CMD_EVOKE,                          /**< 激发物品（使用魔杖、法杖等） */
    CMD_WIELD_WEAPON,                  /**< 装备武器 */
    CMD_WEAPON_SWAP,                    /**< 交换武器（切换主副武器） */
    CMD_FIRE,                           /**< 射击（投掷或射击弹药） */
    CMD_QUIVER_ITEM,                    /**< 选择箭袋物品 */
    CMD_FIRE_ITEM_NO_QUIVER,            /**< 射击物品（不使用箭袋） */
    CMD_WEAR_ARMOUR,                    /**< 穿戴护甲 */
    CMD_REMOVE_ARMOUR,                  /**< 脱下护甲 */
    CMD_WEAR_JEWELLERY,                 /**< 佩戴首饰 */
    CMD_REMOVE_JEWELLERY,               /**< 取下首饰 */
    CMD_CYCLE_QUIVER_FORWARD,           /**< 向前切换箭袋 */
    CMD_CYCLE_QUIVER_BACKWARD,          /**< 向后切换箭袋 */
    CMD_SWAP_QUIVER_RECENT,             /**< 切换到最近使用的箭袋物品 */
    CMD_LIST_ARMOUR,                    /**< 列出护甲 */
    CMD_LIST_JEWELLERY,                 /**< 列出首饰 */
    CMD_LIST_GOLD,                      /**< 列出金币 */
    CMD_ZAP_WAND,                       /**< 施放魔杖 */
    CMD_CAST_SPELL,                     /**< 施放法术 */
    CMD_FORCE_CAST_SPELL,               /**< 强制施法（忽略某些检查） */
    CMD_MEMORISE_SPELL,                 /**< 记忆法术 */
    CMD_USE_ABILITY,                    /**< 使用能力（种族/职业/神祇能力） */
    CMD_QUAFF,                          /**< 饮用（药水） */
    CMD_READ,                           /**< 阅读（卷轴、书籍） */
    CMD_LOOK_AROUND,                    /**< 环顾四周 */
    CMD_WAIT,                           /**< 等待一回合 */
    CMD_SHOUT,                          /**< 呼喊 */
    CMD_CHARACTER_DUMP,                 /**< 角色信息输出 */
    CMD_DISPLAY_COMMANDS,               /**< 显示命令列表 */
    CMD_DISPLAY_INVENTORY,              /**< 显示物品栏 */
    CMD_DISPLAY_KNOWN_OBJECTS,          /**< 显示已知物品 */
    CMD_DISPLAY_MUTATIONS,              /**< 显示变异 */
    CMD_DISPLAY_SKILLS,                 /**< 显示技能 */
    CMD_DISPLAY_MAP,                    /**< 显示地图 */
    CMD_DISPLAY_OVERMAP,                /**< 显示大地图 */
    CMD_DISPLAY_RELIGION,               /**< 显示宗教信息（神祇、虔诚度等） */
    CMD_DISPLAY_RUNES,                  /**< 显示符文 */
    CMD_DISPLAY_CHARACTER_STATUS,       /**< 显示角色状态 */
    CMD_DISPLAY_SPELLS,                 /**< 显示法术列表 */
    CMD_LOOKUP_HELP,                    /**< 查找帮助 */
    CMD_EXPERIENCE_CHECK,               /**< 查看经验值 */
    CMD_ADJUST_INVENTORY,               /**< 调整物品栏（标记、排序等） */
    CMD_REPLAY_MESSAGES,                /**< 重放消息 */
    CMD_REDRAW_SCREEN,                  /**< 重绘屏幕 */
    CMD_MACRO_ADD,                      /**< 添加宏 */
    CMD_MACRO_MENU,                     /**< 宏菜单 */
    CMD_SAVE_GAME,                      /**< 保存游戏 */
    CMD_SAVE_GAME_NOW,                  /**< 立即保存游戏 */
    CMD_SUSPEND_GAME,                   /**< 暂停游戏 */
    CMD_QUIT,                           /**< 退出游戏 */
    CMD_WIZARD,                         /**< 巫术模式（开发者模式） */
    CMD_EXPLORE_MODE,                   /**< 探索模式 */

    CMD_SEARCH_STASHES,                  /**< 搜索储藏 */
    CMD_EXPLORE,                         /**< 自动探索 */
    CMD_EXPLORE_NO_REST,                /**< 不休息的探索 */
    CMD_INTERLEVEL_TRAVEL,              /**< 层级间旅行 */
    CMD_FIX_WAYPOINT,                   /**< 设置路径点 */

    CMD_CLEAR_MAP,                      /**< 清除地图注释 */
    CMD_INSCRIBE_ITEM,                  /**< 为物品刻字 */
    CMD_MAKE_NOTE,                      /**< 做笔记 */
    CMD_RESISTS_SCREEN,                 /**< 抗性屏幕 */

    CMD_READ_MESSAGES,                  /**< 读取消息 */

    CMD_MOUSE_MOVE,                     /**< 鼠标移动 */
    CMD_MOUSE_CLICK,                    /**< 鼠标点击 */

    CMD_ANNOTATE_LEVEL,                 /**< 注释当前层 */

    CMD_AUTOFIGHT,                      /**< 自动战斗 */
    CMD_AUTOFIGHT_NOMOVE,               /**< 不移动的自动战斗 */
    CMD_AUTOFIRE,                       /**< 自动射击 */

    CMD_EQUIP,                          /**< 装备 */
    CMD_UNEQUIP,                        /**< 卸下装备 */

#ifdef USE_TILE
    CMD_ZOOM_IN,                        /**< 放大 */
    CMD_ZOOM_OUT,                       /**< 缩小 */

    CMD_EDIT_PLAYER_TILE,               /**< 编辑角色立绘 */
    CMD_MIN_TILE = CMD_EDIT_PLAYER_TILE, /**< 最小瓦片命令ID */
    CMD_MAX_TILE = CMD_EDIT_PLAYER_TILE, /**< 最大瓦片命令ID */
#endif

#ifdef __ANDROID__
    // toggle the tab icons visibility in the small layout
    CMD_TOGGLE_TAB_ICONS,               /**< 切换标签图标可见性 */
    // toggle the on-screen keyboard visibility
    CMD_TOGGLE_KEYBOARD,                /**< 切换屏幕键盘可见性 */
#endif

    // Repeat previous command
    CMD_PREV_CMD_AGAIN,                 /**< 重复上一个命令 */

    // Repeat next command a given number of times
    CMD_REPEAT_CMD,                     /**< 重复命令指定次数 */

    CMD_SHOW_CHARACTER_DUMP,            /**< 显示角色信息 */
    CMD_GAME_MENU,                      /**< 游戏菜单 */
#ifdef TARGET_OS_MACOSX
    CMD_REVEAL_OPTIONS,                 /**< 显示选项（旧macOS） */
#endif
    CMD_LUA_CONSOLE,                    /**< Lua控制台 */

    CMD_MAX_NORMAL = CMD_LUA_CONSOLE,   /**< 普通命令的最大ID */

    // inventory only
    CMD_SET_SKILL_TARGET,               /**< 设置技能目标 */

    // overmap commands
    CMD_MAP_CLEAR_MAP,                 /**< 清除大地图 */
    CMD_MIN_OVERMAP = CMD_MAP_CLEAR_MAP, /**< 大地图命令起始ID */
    CMD_MAP_ADD_WAYPOINT,               /**< 添加路径点 */
    CMD_MAP_EXCLUDE_AREA,               /**< 排除区域 */
    CMD_MAP_CLEAR_EXCLUDES,             /**< 清除排除区域 */
    CMD_MAP_EXCLUDE_RADIUS,             /**< 按半径排除区域 */

    CMD_MAP_MOVE_LEFT,                  /**< 大地图向左移动 */
    CMD_MAP_MOVE_DOWN,                  /**< 大地图向下移动 */
    CMD_MAP_MOVE_UP,                    /**< 大地图向上移动 */
    CMD_MAP_MOVE_RIGHT,                 /**< 大地图向右移动 */
    CMD_MAP_MOVE_UP_LEFT,               /**< 大地图向左上移动 */
    CMD_MAP_MOVE_DOWN_LEFT,             /**< 大地图向左下移动 */
    CMD_MAP_MOVE_UP_RIGHT,              /**< 大地图向右上移动 */
    CMD_MAP_MOVE_DOWN_RIGHT,            /**< 大地图向右下移动 */

    CMD_MAP_JUMP_LEFT,                  /**< 大地图跳到最左 */
    CMD_MAP_JUMP_DOWN,                  /**< 大地图跳到最下 */
    CMD_MAP_JUMP_UP,                    /**< 大地图跳到最上 */
    CMD_MAP_JUMP_RIGHT,                 /**< 大地图跳到最右 */
    CMD_MAP_JUMP_UP_LEFT,               /**< 大地图跳到左上角 */
    CMD_MAP_JUMP_DOWN_LEFT,             /**< 大地图跳到左下角 */
    CMD_MAP_JUMP_UP_RIGHT,              /**< 大地图跳到右上角 */
    CMD_MAP_JUMP_DOWN_RIGHT,            /**< 大地图跳到右下角 */

    CMD_MAP_NEXT_LEVEL,                 /**< 前往下一层 */
    CMD_MAP_PREV_LEVEL,                 /**< 前往上一层 */
    CMD_MAP_GOTO_LEVEL,                  /**< 前往指定层 */

    CMD_MAP_SCROLL_DOWN,                /**< 大地图向下滚动 */
    CMD_MAP_SCROLL_UP,                  /**< 大地图向上滚动 */

    CMD_MAP_FIND_UPSTAIR,               /**< 寻找上楼楼梯 */
    CMD_MAP_FIND_DOWNSTAIR,             /**< 寻找下楼楼梯 */
    CMD_MAP_FIND_YOU,                   /**< 寻找自己位置 */
    CMD_MAP_FIND_PORTAL,                /**< 寻找传送门 */
    CMD_MAP_FIND_TRAP,                  /**< 寻找陷阱 */
    CMD_MAP_FIND_ALTAR,                 /**< 寻找祭坛 */
    CMD_MAP_FIND_EXCLUDED,              /**< 寻找已排除区域 */
    CMD_MAP_FIND_WAYPOINT,              /**< 寻找路径点 */
    CMD_MAP_FIND_STASH,                 /**< 寻找储藏 */
    CMD_MAP_FIND_STASH_REVERSE,         /**< 反向寻找储藏 */

    CMD_MAP_GOTO_TARGET,                /**< 前往目标 */
    CMD_MAP_ANNOTATE_LEVEL,             /**< 注释大地图层级 */

    CMD_MAP_EXPLORE,                    /**< 大地图探索 */

    CMD_MAP_WIZARD_TELEPORT,            /**< 巫术传送 */
    CMD_MAP_WIZARD_FORGET,              /**< 巫术遗忘 */

    CMD_MAP_DESCRIBE,                   /**< 大地图描述 */

    CMD_MAP_HELP,                       /**< 大地图帮助 */
    CMD_MAP_FORGET,                     /**< 遗忘大地图信息 */
    CMD_MAP_UNFORGET,                   /**< 恢复大地图信息 */

#ifdef USE_TILE
    CMD_MAP_ZOOM_IN,                    /**< 大地图放大 */
    CMD_MAP_ZOOM_OUT,                   /**< 大地图缩小 */
#endif

    CMD_MAP_EXIT_MAP,                   /**< 退出大地图 */

    CMD_MAX_OVERMAP = CMD_MAP_EXIT_MAP, /**< 大地图命令的最大ID */

    // targeting commands
    CMD_TARGET_DOWN_LEFT,               /**< 瞄准左下 */
    CMD_MIN_TARGET = CMD_TARGET_DOWN_LEFT, /**< 目标命令起始ID */
    CMD_TARGET_DOWN,                    /**< 瞄准下方 */
    CMD_TARGET_DOWN_RIGHT,              /**< 瞄准右下 */
    CMD_TARGET_LEFT,                    /**< 瞄准左方 */
    CMD_TARGET_RIGHT,                   /**< 瞄准右方 */
    CMD_TARGET_UP_LEFT,                 /**< 瞄准左上 */
    CMD_TARGET_UP,                      /**< 瞄准上方 */
    CMD_TARGET_UP_RIGHT,                /**< 瞄准右上 */

    CMD_TARGET_DIR_DOWN_LEFT,           /**< 瞄准方向左下 */
    CMD_TARGET_DIR_DOWN,                /**< 瞄准方向下方 */
    CMD_TARGET_DIR_DOWN_RIGHT,          /**< 瞄准方向右下 */
    CMD_TARGET_DIR_LEFT,                /**< 瞄准方向左方 */
    CMD_TARGET_DIR_RIGHT,                /**< 瞄准方向右方 */
    CMD_TARGET_DIR_UP_LEFT,             /**< 瞄准方向左上 */
    CMD_TARGET_DIR_UP,                  /**< 瞄准方向上方 */
    CMD_TARGET_DIR_UP_RIGHT,            /**< 瞄准方向右上 */

    CMD_TARGET_DESCRIBE,                /**< 描述目标 */
    CMD_TARGET_FULL_DESCRIBE,           /**< 完全描述目标 */
    CMD_TARGET_SELECT,                  /**< 选择目标 */
    CMD_TARGET_SELECT_ENDPOINT,        /**< 选择终点 */
    CMD_TARGET_SELECT_FORCE,            /**< 强制选择目标 */
    CMD_TARGET_SELECT_FORCE_ENDPOINT,   /**< 强制选择终点 */
    CMD_TARGET_GET,                      /**< 获取目标 */
    CMD_TARGET_OBJ_CYCLE_BACK,          /**< 向后循环目标物体 */
    CMD_TARGET_OBJ_CYCLE_FORWARD,       /**< 向前循环目标物体 */
    CMD_TARGET_CYCLE_FORWARD,           /**< 向前循环目标 */
    CMD_TARGET_CYCLE_BACK,              /**< 向后循环目标 */
    CMD_TARGET_CYCLE_BEAM,               /**< 循环光束 */
    CMD_TARGET_TOGGLE_BEAM,             /**< 切换光束显示 */
    CMD_TARGET_CANCEL,                  /**< 取消瞄准 */
    CMD_TARGET_EXCLUDE,                  /**< 排除目标 */
    CMD_TARGET_FIND_TRAP,                /**< 寻找可瞄准的陷阱 */
    CMD_TARGET_FIND_PORTAL,             /**< 寻找可瞄准的传送门 */
    CMD_TARGET_FIND_ALTAR,              /**< 寻找可瞄准的祭坛 */
    CMD_TARGET_FIND_UPSTAIR,            /**< 寻找可瞄准的上楼楼梯 */
    CMD_TARGET_FIND_DOWNSTAIR,          /**< 寻找可瞄准的下楼楼梯 */
    CMD_TARGET_FIND_YOU,                /**< 寻找自己 */
    CMD_TARGET_CYCLE_QUIVER_BACKWARD,   /**< 向后循环箭袋 */
    CMD_TARGET_CYCLE_QUIVER_FORWARD,    /**< 向前循环箭袋 */
    CMD_TARGET_SELECT_ACTION,           /**< 选择目标动作 */
    CMD_TARGET_WIZARD_MAKE_FRIENDLY,   /**< 巫术使怪物友好 */
    CMD_TARGET_WIZARD_BLESS_MONSTER,   /**< 巫术祝福怪物 */
    CMD_TARGET_WIZARD_MAKE_SHOUT,       /**< 巫术让怪物呼喊 */
    CMD_TARGET_WIZARD_GIVE_ITEM,        /**< 巫术给予物品 */
    CMD_TARGET_WIZARD_MOVE,            /**< 巫术移动怪物 */
    CMD_TARGET_WIZARD_PATHFIND,        /**< 巫术寻路 */
    CMD_TARGET_WIZARD_MISCAST,         /**< 巫术施放失败 */
    CMD_TARGET_WIZARD_MAKE_SUMMONED,   /**< 巫术召唤怪物 */
    CMD_TARGET_WIZARD_POLYMORPH,       /**< 巫术变形怪物 */
    CMD_TARGET_WIZARD_DEBUG_MONSTER,   /**< 巫术调试怪物 */
    CMD_TARGET_WIZARD_HEAL_MONSTER,    /**< 巫术治疗怪物 */
    CMD_TARGET_WIZARD_HURT_MONSTER,    /**< 巫术伤害怪物 */
    CMD_TARGET_WIZARD_DEBUG_PORTAL,    /**< 巫术调试传送门 */
    CMD_TARGET_WIZARD_KILL_MONSTER,   /**< 巫术杀死怪物 */
    CMD_TARGET_WIZARD_BANISH_MONSTER,  /**< 巫术放逐怪物 */
    CMD_TARGET_WIZARD_CREATE_MIMIC,   /**< 巫术创建诱饵 */
    CMD_TARGET_MOUSE_MOVE,              /**< 鼠标移动瞄准 */
    CMD_TARGET_MOUSE_SELECT,            /**< 鼠标选择目标 */
    CMD_TARGET_HELP,                    /**< 瞄准帮助 */
    CMD_MAX_TARGET = CMD_TARGET_HELP,  /**< 目标命令的最大ID */

    CMD_MENU_UP,                        /**< 菜单上移 */
    CMD_MIN_MENU = CMD_MENU_UP,         /**< 菜单命令起始ID */
    CMD_MENU_DOWN,                      /**< 菜单下移 */
    CMD_MENU_LEFT,                      /**< 菜单左移（多列菜单中切换列） */
    CMD_MENU_RIGHT,                     /**< 菜单右移 */
    CMD_MENU_LINE_UP,                   /**< 菜单行上移（强制滚动） */
    CMD_MENU_LINE_DOWN,                 /**< 菜单行下移 */
    CMD_MENU_PAGE_UP,                   /**< 菜单向上翻页 */
    CMD_MENU_PAGE_DOWN,                 /**< 菜单向下翻页 */
    CMD_MENU_SCROLL_TO_TOP,             /**< 菜单滚动到顶部 */
    CMD_MENU_SCROLL_TO_END,             /**< 菜单滚动到底部 */
    CMD_MENU_SEARCH,                    /**< 菜单搜索 */
    CMD_MENU_CYCLE_MODE,                /**< 循环菜单模式 */
    CMD_MENU_CYCLE_MODE_REVERSE,        /**< 反向循环菜单模式 */
    CMD_MENU_CYCLE_HEADERS,             /**< 循环菜单标题 */
    CMD_MENU_HELP,                      /**< 菜单帮助 */
    CMD_MENU_SELECT,                    /**< 菜单选择 */
    CMD_MENU_EXAMINE,                   /**< 菜单检查 */
    CMD_MENU_EXIT,                      /**< 退出菜单 */
    CMD_MAX_MENU = CMD_MENU_EXIT,       /**< 菜单命令的最大ID */

    // allow multiselect keybinds to override default menu keybinds
    CMD_MENU_ACCEPT_SELECTION,          /**< 菜单接受选择 */
    CMD_MIN_MENU_MS = CMD_MENU_ACCEPT_SELECTION, /**< 多选菜单起始ID */
    CMD_MENU_SELECT_ALL,                /**< 菜单全选 */
    CMD_MENU_CLEAR_SELECTION,           /**< 清除菜单选择 */
    CMD_MENU_INVERT_SELECTION,          /**< 反转菜单选择 */
    CMD_MENU_TOGGLE_SELECTED,           /**< 切换菜单项选中状态 */
    CMD_MAX_MENU_MS = CMD_MENU_TOGGLE_SELECTED, /**< 多选菜单的最大ID */

#ifdef USE_TILE
    // Tile doll editing screen
    CMD_DOLL_RANDOMIZE,                 /**< 随机角色立绘 */
    CMD_MIN_DOLL = CMD_DOLL_RANDOMIZE,  /**< 立绘命令起始ID */
    CMD_DOLL_SELECT_NEXT_DOLL,          /**< 选择下一个立绘 */
    CMD_DOLL_SELECT_PREV_DOLL,          /**< 选择上一个立绘 */
    CMD_DOLL_SELECT_NEXT_PART,          /**< 选择下一个部件 */
    CMD_DOLL_SELECT_PREV_PART,          /**< 选择上一个部件 */
    CMD_DOLL_CHANGE_PART_NEXT,          /**< 改变下一部件 */
    CMD_DOLL_CHANGE_PART_PREV,          /**< 改变上一部件 */
    CMD_DOLL_CONFIRM_CHOICE,            /**< 确认立绘选择 */
    CMD_DOLL_COPY,                      /**< 复制立绘 */
    CMD_DOLL_PASTE,                     /**< 粘贴立绘 */
    CMD_DOLL_TAKE_OFF,                  /**< 脱下立绘装备 */
    CMD_DOLL_TAKE_OFF_ALL,             /**< 脱下所有立绘装备 */
    CMD_DOLL_TOGGLE_EQUIP,              /**< 切换立绘装备 */
    CMD_DOLL_TOGGLE_EQUIP_ALL,          /**< 切换所有立绘装备 */
    CMD_DOLL_JOB_DEFAULT,               /**< 默认立绘配置 */
    CMD_DOLL_CHANGE_MODE,               /**< 改变立绘模式 */
    CMD_DOLL_SAVE,                      /**< 保存立绘 */
    CMD_DOLL_QUIT,                      /**< 退出立绘编辑 */
    CMD_MAX_DOLL = CMD_DOLL_QUIT,       /**< 立绘命令的最大ID */
#endif

    // Disable/enable -more- prompts.
    CMD_DISABLE_MORE,                   /**< 禁用更多提示 */
    CMD_MIN_SYNTHETIC = CMD_DISABLE_MORE, /**< 合成命令起始ID */
    CMD_ENABLE_MORE,                   /**< 启用更多提示 */
    CMD_UNWIELD_WEAPON,                 /**< 放下武器 */

    // [ds] Silently ignored, requests another round of input.
    CMD_NEXT_CMD,                       /**< 下一命令（静默忽略，请求继续输入） */

    // Must always be last
    CMD_MAX_CMD                         /**< 命令枚举的最大值 */
};
