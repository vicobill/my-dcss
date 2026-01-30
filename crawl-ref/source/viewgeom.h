#pragma once

#include "tilecell.h"
#include "coord-def.h"

struct screen_cell_t
{
    // Console output part.
    char32_t glyph;
    uint16_t colour; // TODO: check if this is real colour (8 bit)
    // Tiles output part.
#ifdef USE_TILE
    uint16_t flash_colour = 0;
    uint16_t flash_alpha = 0;
    packed_cell tile;
#endif
};

class crawl_view_buffer
{
public:
    crawl_view_buffer();
    crawl_view_buffer(const Vector2Int &sz);
    crawl_view_buffer(const crawl_view_buffer &rhs);
    ~crawl_view_buffer();

    Vector2Int size() const { return m_size; }
    bool empty() const;

    operator screen_cell_t * () { return m_buffer; }
    operator const screen_cell_t * () const { return m_buffer; }
    const crawl_view_buffer & operator =(crawl_view_buffer rhs);

    template<class Indexer>
    screen_cell_t& operator () (const Indexer &i)
    {
        ASSERT(i.x >= 0 && i.y >= 0 && i.x < m_size.x && i.y < m_size.y);
        return m_buffer[i.y*m_size.x + i.x];
    }

    void fill(const screen_cell_t& value);
    void clear();
    void draw();
private:
    void resize(const Vector2Int &sz);
    Vector2Int m_size;
    screen_cell_t *m_buffer;
};

struct crawl_view_geometry
{
public:
    Vector2Int termp;               // Left-top pos of terminal.
    Vector2Int termsz;              // Size of the terminal.
    Vector2Int viewp;               // Left-top pos of viewport.
    Vector2Int viewsz;              // Size of the viewport (play area).
    Vector2Int hudp;                // Left-top pos of status area.
    Vector2Int hudsz;               // Size of the status area.
    Vector2Int msgp;                // Left-top pos of the message pane.
    Vector2Int msgsz;               // Size of the message pane.
    Vector2Int mlistp;              // Left-top pos of the monster list.
    Vector2Int mlistsz;             // Size of the monster list.

    Vector2Int vgrdc;               // What grid pos is at the centre of the view
                                   // usually you.pos().

    Vector2Int viewhalfsz;

    Vector2Int glos1, glos2;        // LOS limit grid coords (inclusive)
    Vector2Int vlos1, vlos2;        // LOS limit viewport coords (inclusive)

    Vector2Int mousep;              // Where the mouse is.

private:
    Vector2Int last_player_pos;

public:
    crawl_view_geometry();
    void init_geometry();

    void init_view();
    void set_player_at(const Vector2Int &c, bool force_centre = false);
    // Set new location, but preserve scrolling as if the player didn't move.
    void shift_player_to(const Vector2Int &c);
    // Recalculate vlos1 and vlos2.
    void calc_vlos();

    inline Vector2Int view2grid(const Vector2Int &pos) const
    {
        return pos - viewhalfsz + vgrdc - Vector2Int(1, 1);
    }

    inline Vector2Int grid2view(const Vector2Int &pos) const
    {
        return pos - vgrdc + viewhalfsz + Vector2Int(1, 1);
    }

    inline Vector2Int view2show(const Vector2Int &pos) const
    {
        return pos - vlos1;
    }

    inline Vector2Int show2view(const Vector2Int &pos) const
    {
        return pos + vlos1;
    }

    inline Vector2Int grid2show(const Vector2Int &pos) const
    {
        return view2show(grid2view(pos));
    }

    inline Vector2Int show2grid(const Vector2Int &pos) const
    {
        return view2grid(show2view(pos));
    }

    inline Vector2Int screen2view(const Vector2Int& pos) const
    {
        return pos - viewp + termp;
    }

    inline Vector2Int view2screen(const Vector2Int& pos) const
    {
        return pos + viewp - termp;
    }

    inline Vector2Int screen2grid(const Vector2Int& pos) const
    {
        return view2grid(screen2view(pos));
    }

    inline Vector2Int grid2screen(const Vector2Int& pos) const
    {
        return view2screen(grid2view(pos));
    }

    Vector2Int glosc() const
    {
        return (glos1 + glos2) / 2;
    }

    bool in_los_bounds_g(const Vector2Int &c) const
    {
        return c.x >= glos1.x && c.x <= glos2.x
               && c.y >= glos1.y && c.y <= glos2.y;
    }

    bool in_los_bounds_v(const Vector2Int &c) const
    {
        return in_los_bounds_g(view2grid(c));
    }

    bool in_viewport_v(const Vector2Int &c) const
    {
        return c.x > 0 && c.y > 0
               && c.x <= viewsz.x && c.y <= viewsz.y;
    }

    bool in_viewport_s(const Vector2Int &c) const
    {
        return in_viewport_v(screen2view(c));
    }

    bool in_viewport_g(const Vector2Int &c) const
    {
        return in_viewport_v(grid2view(c));
    }
};

extern crawl_view_geometry crawl_view;

static inline Vector2Int view2grid(const Vector2Int &pos)
{
    return crawl_view.view2grid(pos);
}

static inline Vector2Int grid2view(const Vector2Int &pos)
{
    return crawl_view.grid2view(pos);
}

static inline Vector2Int view2show(const Vector2Int &pos)
{
    return crawl_view.view2show(pos);
}

static inline Vector2Int show2view(const Vector2Int &pos)
{
    return crawl_view.show2view(pos);
}

static inline Vector2Int grid2show(const Vector2Int &pos)
{
    return crawl_view.grid2show(pos);
}

static inline Vector2Int show2grid(const Vector2Int &pos)
{
    return crawl_view.show2grid(pos);
}

static inline bool in_los_bounds_v(const Vector2Int& pos)
{
    return crawl_view.in_los_bounds_v(pos);
}

static inline bool in_los_bounds_g(const Vector2Int& pos)
{
    return crawl_view.in_los_bounds_g(pos);
}
