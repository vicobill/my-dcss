#ifdef USE_TILE_LOCAL
#pragma once

#include <vector>

#include "cursor-type.h"
#include "text-tag-type.h"
#include "tiledgnbuf.h"
#include "tilereg.h"
#include "viewgeom.h"

class mcache_entry;

struct TextTag
{
    string tag;
    Vector2Int gc;
};

bool tile_dungeon_tip(const Vector2Int &gc, string &tip);
int tile_click_cell(const Vector2Int &gc, unsigned char mod);

class DungeonRegion : public TileRegion
{
public:
    DungeonRegion(const TileRegionInit &init);
    virtual ~DungeonRegion();

    virtual void render() override;
    virtual void clear() override;
    virtual int handle_mouse(wm_mouse_event &event) override;
    virtual bool update_tip_text(string &tip) override;
    virtual bool update_alt_text(string &alt) override;
    virtual void on_resize() override;
    void config_glyph_font();
    virtual bool inside(int px, int py) override;

    void load_dungeon(const crawl_view_buffer &vbuf, const Vector2Int &gc);
    void place_cursor(cursor_type type, const Vector2Int &gc);
    bool on_screen(const Vector2Int &gc) const;

    void clear_text_tags(text_tag_type type);
    void add_text_tag(text_tag_type type, const string &tag,
                      const Vector2Int &gc);

    const Vector2Int &get_cursor() const { return m_cursor[CURSOR_MOUSE]; }
    void to_screen_coords(const Vector2Int &gc, Vector2Int *pc) const;

    int tile_iw, tile_ih;

protected:
    void recalculate() override;
    void pack_buffers();
    void pack_glyph_at(screen_cell_t *vbuf_cell, int vx, int vy);
    void pack_cursor(cursor_type type, uint32_t tile);

    void draw_minibars();

    int get_buffer_index(const Vector2Int &gc);

    crawl_view_buffer m_vbuf;
    int m_cx_to_gx;
    int m_cy_to_gy;
    Vector2Int m_cursor[CURSOR_MAX];
    Vector2Int m_last_clicked_grid;
    vector<TextTag> m_tags[TAG_MAX];

    DungeonCellBuffer m_buf_dngn;
    ShapeBuffer m_buf_flash;
    int m_font_dx;
    int m_font_dy;
};

#endif
