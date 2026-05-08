/**
 * @file
 * @brief 地道挖掘算法，用于在地图上挖掘迷宫式通道。
 *
 * 通过邻居约束和随机连接概率，在给定的地图线上生成地道网络结构。
 **/

#pragma once

class map_lines;

/**
 * @brief 在地图上执行地道挖掘。
 * @param map       地图线条对象。
 * @param ngb_min   最少邻居数，默认2。
 * @param ngb_max   最大邻居数，默认3。
 * @param connchance 连接概率（0-100），默认0。
 * @param cellnum   起始单元格编号，-1表示随机选择。
 * @param top       最大尝试次数，默认125。
 **/
void delve(map_lines *map, int ngb_min = 2, int ngb_max = 3,
                           int connchance = 0, int cellnum = -1, int top = 125);
