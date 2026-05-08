/**
 * @file ctest.h
 * @brief 测试运行函数声明
 * @details 提供测试框架的入口函数声明，用于运行 Crawl 的内部测试。
**/

#pragma once

#include "macros.h"

/** @brief 运行所有测试并退出
 *  @details 此函数执行游戏内置测试套件，测试完成后不会返回。
 */
NORETURN void run_tests();
