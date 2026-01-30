/**
 * @file
 * @brief Stuff related to conducts.
**/

#pragma once

#include "beam-type.h"
#include "conduct-type.h"
#include "god-type.h"
#include "kill-method-type.h"

// Calls did_god_conduct() when the object goes out of scope.
struct god_conduct_trigger
{
    conduct_type conduct;
    int pgain;
    bool known;
    unique_ptr<Monster> victim;

    god_conduct_trigger(conduct_type c = NUM_CONDUCTS,
                        int pg = 0,
                        bool kn = true,
                        const Monster* vict = nullptr);

    void set(conduct_type c = NUM_CONDUCTS,
             int pg = 0,
             bool kn = true,
             const Monster* vict = nullptr);

    ~god_conduct_trigger();
};

void did_kill_conduct(conduct_type thing_done, const Monster &victim);
void did_god_conduct(conduct_type thing_done, int level, bool known = true,
                     const Monster* victim = nullptr);
void set_attack_conducts(god_conduct_trigger conduct[3], const Monster &mon,
                         bool known = true);
void did_hurt_monster(const Monster &victim, int damage_done,
                      EBeamType flavour, kill_method_type kill_type);

void god_conduct_turn_start();

bool god_punishes_memorising_spells(EGodType god);
bool god_punishes_spell(ESpellType spell, EGodType god);

conduct_type god_hates_item_handling(const item_def& item);

string get_god_likes(EGodType which_god);
string get_god_dislikes(EGodType which_god);
string conduct_description(conduct_type conduct);
