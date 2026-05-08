/**
 * @file errors.h
 * @brief 错误处理与异常定义
 * @details 提供游戏中的致命错误、系统错误、存档损坏等异常处理机制。
 *          定义了用于报告致命错误和测试失败的工具函数。
 */

#pragma once

#include "tag-version.h"
#include <stdexcept>

/** @brief 致命错误报告（不返回） */
NORETURN void fail(PRINTF(0, ));
/** @brief 系统级致命错误报告（不返回） */
NORETURN void sysfail(PRINTF(0, ));
/** @brief 存档损坏错误报告（不返回） */
NORETURN void corrupted(PRINTF(0, ));
/**
 * @brief 转储测试失败信息
 * @param fails 失败描述
 * @param name 测试名称
 */
void dump_test_fails(string fails, string name);

/**
 * @brief 外部失败异常
 * @details 表示由外部因素引起的失败，如文件缺失或无效状态。
 */
struct ext_fail_exception : public runtime_error
{
    /** @param msg 异常描述信息 */
    ext_fail_exception(const string &msg) : runtime_error(msg) {}
    /** @param msg 异常描述信息 */
    ext_fail_exception(const char *msg) : runtime_error(msg) {}
};

/**
 * @brief 存档损坏异常
 * @details 当加载的存档文件已损坏时抛出此异常。继承自 ext_fail_exception。
 */
struct corrupted_save : public ext_fail_exception
{
    /** @param msg 异常描述信息 */
    corrupted_save(const string &msg) : ext_fail_exception(msg) {}
    /** @param msg 异常描述信息 */
    corrupted_save(const char *msg) : ext_fail_exception(msg) {}
    /**
     * @param msg 异常描述信息
     * @param v 存档版本号
     */
    corrupted_save(const string &msg, save_version v) :
                ext_fail_exception(msg), version(v)
    {
    }

    /** @brief 存档版本号（默认为 -1,-1） */
    save_version version;
};

/** @brief 游戏是否正在崩溃中 */
extern bool CrawlIsCrashing;
