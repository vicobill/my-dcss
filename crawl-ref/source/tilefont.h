#pragma once

#include "defines.h"
#include "glwrapper.h"

extern VColour term_colours[NUM_TERM_COLOURS];

class FontBuffer;
class formatted_string;
class GenericTexture;

class FontWrapper
{
public:
    // Static creation functions.
    // Implementation-specific files (e.g. fontwrapper-ft.cc) should
    // contain their own version of this factory function.
    static FontWrapper *create();

    virtual ~FontWrapper() {}

    // font loading
    virtual bool load_font(const char *font_name, uint32_t font_size) = 0;
    virtual bool configure_font() = 0;
    virtual bool resize(uint32_t size) = 0;

    // render just text
    virtual void render_textblock(uint32_t x, uint32_t y,
                                  char32_t *chars, uint8_t *colours,
                                  uint32_t width, uint32_t height,
                                  bool drop_shadow = false) = 0;

    // render text + background box
    virtual void render_tooltip(uint32_t x, uint32_t y,
                               const formatted_string &text,
                               const Vector2Int &min_pos,
                               const Vector2Int &max_pos) = 0;

    virtual void render_string(uint32_t x, uint32_t y,
                               const formatted_string &text) = 0;

    virtual void render_hover_string(uint32_t x, uint32_t y,
                               const formatted_string &text) = 0;

    // FontBuffer helper functions
    virtual void store(FontBuffer &buf, float &x, float &y,
                       const string &s, const VColour &c) = 0;
    virtual void store(FontBuffer &buf, float &x, float &y,
                       const string &s,
                       const VColour &fg, const VColour &bg) = 0;
    virtual void store(FontBuffer &buf, float &x, float &y,
                       const formatted_string &fs) = 0;
    virtual void store(FontBuffer &buf, float &x, float &y, char32_t c,
                       const VColour &col) = 0;
    virtual void store(FontBuffer &buf, float &x, float &y, char32_t c,
                       const VColour &fg_col, const VColour &bg_col) = 0;

    virtual uint32_t char_width(bool logical=true) const = 0;
    virtual uint32_t char_height(bool logical=true) const = 0;
    virtual uint32_t max_width(int length, bool logical=true) const = 0;
    virtual uint32_t max_height(int length, bool logical=true) const = 0;

    virtual uint32_t string_width(const char *text, bool logical=true)  = 0;
    virtual uint32_t string_width(const formatted_string &str, bool logical=true)  = 0;
    virtual uint32_t string_height(const char *text, bool logical=true) const = 0;
    virtual uint32_t string_height(const formatted_string &str, bool logical=true) const = 0;

    // Try to split this string to fit in w x h pixel area.
    virtual formatted_string split(const formatted_string &str,
                                   uint32_t max_width,
                                   uint32_t max_height) = 0;

   virtual const GenericTexture *font_tex() const = 0;
};
