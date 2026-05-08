/** @file format.h
 * @brief 格式化字符串定义
 * @details 定义 formatted_string 类及其操作类型，用于游戏中支持颜色标记的
 *          文本渲染系统。提供带颜色和背景标记的富文本字符串处理能力。
 */

#pragma once

#include <string>
#include <vector>

#include "externs.h"
#include "macros.h"

using std::string;

/** 格式化字符串操作类型
 * @details 定义 formatted_string 序列中的基本操作类型，包括颜色设置和文本添加。
 */
enum fs_op_type
{
    FSOP_COLOUR,    /**< 设置前景颜色 */
    FSOP_TEXT,      /**< 添加文本内容 */
    FSOP_BG,        /**< 设置背景颜色 */
};

/** 格式化字符串类
 * @details 支持颜色标记的富文本字符串，用于游戏界面的文本显示。
 *          内部使用操作序列（fs_op）存储颜色变化和文本内容。
 *          提供分割、截断、大小写转换等多种文本处理方法。
 */
class formatted_string
{
public:
    explicit formatted_string(int init_colour = 0);             /**< 以指定初始颜色构造 */
    explicit formatted_string(const string &s, int init_colour = 0); /**< 以字符串和初始颜色构造 */

    operator string() const;                                    /**< 转换为纯字符串 */
    void display(int start = 0, int end = -1) const;            /**< 显示格式化字符串的指定范围 */
    string tostring(int start = 0, int end = -1) const;         /**< 转换为纯文本字符串 */
    string to_colour_string(int default_colour=COLOUR_INHERIT) const; /**< 转换为带颜色标记的字符串 */

    void cprintf(PRINTF(1, ));                                  /**< 格式化输出（类似 printf） */
    void cprintf(const string &s);                              /**< 追加字符串 */
    void add_glyph(cglyph_t g);                                 /**< 添加字符字形 */
    void textcolour(int colour);                                /**< 设置文本前景色 */
    void textbackground(int colour);                            /**< 设置文本背景色 */
    formatted_string chop(int length, bool pad=false) const;    /**< 按字符数截断 */
    formatted_string chop_bytes(int length) const;              /**< 按字节数截断 */
    formatted_string substr_bytes(int pos, int length) const;   /**< 按字节位置取子串 */
    formatted_string trim() const;                              /**< 去除首尾空白 */
    void del_char();                                            /**< 删除最后一个字符 */
    void all_caps();                                            /**< 转换为全大写 */
    void capitalise();                                          /**< 首字母大写 */
    void filter_lang();                                         /**< 语言过滤 */

    void clear();                                               /**< 清空内容 */
    bool empty() const;                                         /**< 是否为空 */

    void swap(formatted_string& other);                         /**< 交换内容 */

    int width() const;                                          /**< 获取显示宽度 */

    bool operator < (const formatted_string &other) const;      /**< 小于比较 */
    bool operator == (const formatted_string &other) const;     /**< 等于比较 */
    const formatted_string &operator += (const formatted_string &other); /**< 追加格式化字符串 */
    const formatted_string &operator += (const string &other);  /**< 追加普通字符串 */
    char &operator [] (size_t idx);                             /**< 索引访问字符 */

public:
    /** 解析带颜色标记的字符串 */
    static formatted_string parse_string(
            const string &s,
            int main_colour = LIGHTGREY);

    /** 将字符串解析为多个格式化字符串（支持换行分割） */
    static void parse_string_to_multiple(const string &s,
                                         vector<formatted_string> &out,
                                         int wrap_col = 0);


private:
    static int get_colour(const string &tag);       /**< 从标记字符串获取颜色值 */
    int find_last_colour() const;                   /**< 查找最近的格式颜色 */

    static void parse_string1(const string &s, formatted_string &fs,
                              vector<int> &colour_stack,
                              vector<int> &bg_stack);

public:
    /** 格式化字符串操作单元
     * @details 表示格式化字符串序列中的一个原子操作，
     *          可以是颜色改变或文本内容添加。
     */
    struct fs_op
    {
        fs_op_type type;    /**< 操作类型：颜色设置或文本添加 */
        int colour;         /**< 颜色值（对 FSOP_TEXT 无效） */
        string text;        /**< 文本内容（对 FSOP_COLOUR/FSOP_BG 为空） */

        fs_op(int _colour, bool fg=true)
            : type(fg ? FSOP_COLOUR : FSOP_BG), colour(_colour), text()
        {
        }

        fs_op(const string &s) : type(FSOP_TEXT), colour(-1), text(s)
        {
        }

        bool operator == (const fs_op &other) const
        {
            return type == other.type
                && colour == other.colour
                && text == other.text;
        }
        void display() const;   /**< 显示该操作单元的内容 */
    };

    typedef vector<fs_op> oplist;   /**< 操作单元列表类型 */
    oplist ops;                     /**< 格式化操作序列 */
};

template<typename R>
formatted_string operator+(const formatted_string& lhs, const R&& rhs)
{
    formatted_string ret = lhs;
    ret += rhs;
    return ret;
}

template<typename R>
formatted_string&& operator+(formatted_string&& lhs, const R&& rhs)
{
    lhs += rhs;
    return std::move(lhs);
}

inline formatted_string operator+(const formatted_string& lhs, const char* rhs)
{
    formatted_string ret = lhs;
    ret += rhs;
    return ret;
}

inline formatted_string&& operator+(formatted_string&& lhs, const char* rhs)
{
    lhs += rhs;
    return std::move(lhs);
}

int count_linebreaks(const formatted_string& fs);

void display_tagged_block(const string& s);
