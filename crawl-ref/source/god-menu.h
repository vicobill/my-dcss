/**
 * @file
 * @brief Declarations for the god menu.
 */

#pragma once

#include "god-type.h"
#include "menu.h"

class GodMenuEntry : public MenuEntry
{
public:
    GodMenuEntry(EGodType god, bool long_name = false);

    virtual string _get_text_preface() const override;

public:
    EGodType god;

private:
    string colour_text;
};
