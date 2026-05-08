/**
 * @file
 * @brief DGL 简单消息系统：跨服务器实例的消息收发。
 * @details 提供了在 DGL（Dungeon Graph Library）多服务器环境中收发简单消息的功能。
 */

#pragma once

#ifdef DGL_SIMPLE_MESSAGING

/** @brief 读取待处理的消息队列。 */
void read_messages();
/** @brief 检查并处理新到达的消息。 */
void check_messages();

#endif
