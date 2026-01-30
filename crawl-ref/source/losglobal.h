#pragma once

#include "los-type.h"

void invalidate_los_around(const Vector2Int& p);
void invalidate_los();

bool cell_see_cell(const Vector2Int& p, const Vector2Int& q, los_type l);
