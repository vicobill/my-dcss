/**
 * @file
 * @brief Representation of a coordinate pair (usually an on-map location).
**/

#pragma once

#include <algorithm>
#include <ostream>

using std::min;
using std::max;
using std::pair;
using std::ostream;

// Constexpr sign.
template <typename Z> static constexpr Z sgn(Z x)
{
    return x < 0 ? -1 : (x > 0 ? 1 : 0);
}

// Constexpr absolute value.
template <typename Z> static constexpr Z abs_ce(Z x)
{
    return x < 0 ? -x : x;
}

struct Vector2Int
{
    int         x;
    int         y;

    constexpr Vector2Int(int x_in, int y_in) : x(x_in), y(y_in) { }
    constexpr Vector2Int() : Vector2Int(0,0) { }

    void set(int xi, int yi)
    {
        x = xi;
        y = yi;
    }

    void reset()
    {
        set(0, 0);
    }

    constexpr int distance_from(const Vector2Int &b) const
    {
        return (b - *this).rdist();
    }

    constexpr bool operator == (const Vector2Int &other) const
    {
        return x == other.x && y == other.y;
    }

    constexpr bool operator != (const Vector2Int &other) const
    {
        return !operator == (other);
    }

    constexpr bool operator <  (const Vector2Int &other) const
    {
        return x < other.x || (x == other.x && y < other.y);
    }

    constexpr bool operator >  (const Vector2Int &other) const
    {
        return x > other.x || (x == other.x && y > other.y);
    }

    constexpr bool operator<= (const Vector2Int &other) const
    {
        return operator== (other) || operator< (other);
    }

    constexpr bool operator>= (const Vector2Int &other) const
    {
        return operator== (other) || operator> (other);
    }

    const Vector2Int &operator += (const Vector2Int &other)
    {
        x += other.x;
        y += other.y;
        return *this;
    }

    const Vector2Int &operator += (int offset)
    {
        x += offset;
        y += offset;
        return *this;
    }

    const Vector2Int &operator -= (const Vector2Int &other)
    {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    const Vector2Int &operator -= (int offset)
    {
        x -= offset;
        y -= offset;
        return *this;
    }

    const Vector2Int &operator /= (int div)
    {
        x /= div;
        y /= div;
        return *this;
    }

    const Vector2Int &operator *= (int mul)
    {
        x *= mul;
        y *= mul;
        return *this;
    }

    constexpr Vector2Int operator + (const Vector2Int &other) const
    {
        return { x + other.x, y + other.y };
    }

    constexpr Vector2Int operator + (int other) const
    {
        return *this + Vector2Int(other, other);
    }

    constexpr Vector2Int operator - (const Vector2Int &other) const
    {
        return { x - other.x, y - other.y };
    }

    constexpr Vector2Int operator -() const
    {
        return { -x, -y };
    }

    constexpr Vector2Int operator - (int other) const
    {
        return *this - Vector2Int(other, other);
    }

    constexpr Vector2Int operator / (int div) const
    {
        return { x / div, y / div };
    }

    constexpr Vector2Int operator * (int mul) const
    {
        return { x * mul, y * mul };
    }

    constexpr Vector2Int sgn() const
    {
        return Vector2Int(::sgn(x), ::sgn(y));
    }

    constexpr int abs() const
    {
        return x * x + y * y;
    }

    constexpr int rdist() const
    {
        // Replace with max(abs_ce(x), abs_ce(y) when we require C++14.
        return abs_ce(x) > abs_ce(y) ? abs_ce(x) : abs_ce(y);
    }

    constexpr bool origin() const
    {
        return !x && !y;
    }

    constexpr bool zero() const
    {
        return origin();
    }

    constexpr bool equals(const int xi, const int yi) const
    {
        return *this == Vector2Int(xi, yi);
    }

    const Vector2Int clamped(const Vector2Int &tl, const Vector2Int &br) const
    {
        return Vector2Int(min(max(x, tl.x), br.x), min(max(y, tl.y), br.y));
    }

    const Vector2Int clamped(const pair<Vector2Int, Vector2Int> &bounds) const
    {
        return clamped(bounds.first, bounds.second);
    }
};

typedef pair<Vector2Int, int> coord_weight;

inline ostream& operator << (ostream& ostr, Vector2Int const& value)
{
    ostr << "Vector2Int(" << value.x << ", " << value.y << ")";
    return ostr;
}

namespace std {
    template <>
    struct hash<Vector2Int>
    {
        constexpr size_t operator()(const Vector2Int& c) const
        {
            // lazy assumption: no coordinate will ever be bigger than 2^16
            return (c.x << 16) + c.y;
        }
    };
}
