/**
 * @file
 * @brief God-granted abilities.
**/

#pragma once

#include "ability-type.h"
#include "beh-type.h"
#include "enum.h"
#include "god-type.h"
#include "item-prop-enum.h" // EBrandType
#include "los-type.h"
#include "mutation-type.h"
#include "random.h"
#include "recite-eligibility.h"
#include "recite-type.h"
#include "spl-cast.h"

class dist;

#define AVAILABLE_SAC_KEY "available_sacrifices"
#define HEALTH_SAC_KEY "current_health_sacrifice"
#define ESSENCE_SAC_KEY "current_essence_sacrifice"
#define PURITY_SAC_KEY "current_purity_sacrifice"
#define ARCANA_SAC_KEY "current_arcane_sacrifices"

#define RU_SACRIFICE_PROGRESS_KEY "ru_progress_to_next_sacrifice"
#define RU_SACRIFICE_DELAY_KEY "ru_sacrifice_delay"
#define RU_SACRIFICE_PENALTY_KEY "ru_sacrifice_penalty"
#define RU_SAC_XP_LEVELS 1

#define OKAWARU_DUEL_TARGET_KEY "okawaru_duel_target"
#define OKAWARU_DUEL_CURRENT_KEY "okawaru_duel_current"
#define OKAWARU_DUEL_ABANDONED_KEY "okawaru_duel_abandoned"
#define OKAWARU_DUEL_ORIG_HP_KEY "okawaru_duel_hp"
#define OKAWARU_DUEL_ORIG_MP_KEY "okawaru_duel_mp"
#define OKAWARU_DUEL_ITEMS_KEY "okawaru_duel_floor_items"

#define BEOGH_DAMAGE_DONE_KEY "beogh_damage_done"
#define ORCIFICATION_LEVEL_KEY "orcification_level"

const char * const GOZAG_POTIONS_KEY = "gozag_potions%d";
const char * const GOZAG_PRICE_KEY = "gozag_price%d";

const char * const GOZAG_SHOPKEEPER_NAME_KEY = "gozag_shopkeeper_%d";
const char * const GOZAG_SHOP_TYPE_KEY       = "gozag_shop_type_%d";
const char * const GOZAG_SHOP_SUFFIX_KEY     = "gozag_shop_suffix_%d";
const char * const GOZAG_SHOP_COST_KEY       = "gozag_shop_cost_%d";

#define GOZAG_GOLD_AURA_KEY "gozag_gold_aura_amount"
#define GOZAG_GOLD_AURA_MAX 10
#define GOZAG_POTION_PETITION_AMOUNT 400
#define GOZAG_SHOP_BASE_MULTIPLIER 100
#define GOZAG_SHOP_MOD_MULTIPLIER 25
#define GOZAG_BRIBE_AMOUNT 3000
#define GOZAG_MAX_BRIBABILITY 8
#define GOZAG_MAX_POTIONS 3
#define GOZAG_MAX_SHOPS 3

#define USKAYAW_AUDIENCE_TIMER "uskayaw_audience_timer"
#define USKAYAW_BOND_TIMER "uskayaw_bond_timer"
#define USKAYAW_NUM_MONSTERS_HURT "uskayaw_num_monsters_hurt"
#define USKAYAW_MONSTER_HURT_VALUE "uskayaw_monster_hurt_value"
#define USKAYAW_AUT_SINCE_PIETY_GAIN "uskayaw_aut_since_piety_gain"

#define WU_JIAN_HEAVENLY_STORM_KEY "wu_jian_heavenly_storm_amount"
#define WU_JIAN_HEAVENLY_STORM_INITIAL 5
#define WU_JIAN_HEAVENLY_STORM_MAX 15

#define AVAILABLE_CURSE_KEY "available_curses"
#define CURSE_KNOWLEDGE_KEY "current_curse_offer"

#define ASHENZARI_CURSE_PROGRESS_KEY "ashenzari_progress_to_next_curse"
#define ASHENZARI_CURSE_DELAY_KEY "ashenzari_curse_delay"
#define ASHENZARI_BASE_PIETY 2
#define ASHENZARI_PIETY_SCALE 168

#define YRED_TORCH_POWER_KEY "yred_torch_power"
#define YRED_TORCH_USED_KEY "yred_torch_used"
#define YRED_KILLS_LOGGED_KEY "yred_souls_scoured"
#define YRED_BLASPHEMY_CENTER_KEY "blasphemy_center"
#define YRED_SHACKLES_KEY "shackles_bound"

#define NIGHTFALL_INITIAL_DUR_KEY "nightfall_initial_dur"
#define DITHMENOS_MARIONETTE_SPELLS_KEY "marionette_spells_valid"

#define MAKHLEB_OFFERED_MARKS_KEY "makhleb_offered_marks"
#define MAKHLEB_ATROCITY_STACKS_KEY "makhleb_atrocity_stacks"
#define MAKHLEB_ATROCITY_MAX_STACKS 3
#define MAKHLEB_SLAUGHTER_BOOST_KEY "makhleb_slaughter_slaying"
#define MAKHLEB_CRUCIBLE_VICTIM_KEY "makhleb_crucible_victim"
#define MAKHLEB_CRUCIBLE_DEBT_KEY "makhleb_crucible_debt"

struct Bolt;
class stack_iterator;

typedef FixedVector<int, NUM_RECITE_TYPES> recite_counts;

int capstone_piety_rank(EGodType god);
bool can_do_capstone_ability(EGodType god);
bool bless_weapon(EGodType god, EBrandType brand, colour_t colour);
bool zin_donate_gold();
string zin_recite_text(const int seed, const int prayertype, int step);
bool zin_check_able_to_recite(bool quiet = false);
vector<Vector2Int> find_recite_targets();
recite_eligibility zin_check_recite_to_single_monster(const Monster *mon,
                                                  recite_counts &eligibility,
                                                  bool quiet = false);
int zin_check_recite_to_monsters(bool quiet = false);
bool zin_recite_to_single_monster(const Vector2Int& where);
int zin_recite_power();
bool zin_vitalisation();
void zin_remove_divine_stamina();
ESpret zin_imprison(const Vector2Int& target, bool fail);
void zin_sanctuary();

void tso_divine_shield();
void tso_expend_divine_shield_charge();

void elyvilon_purification();
void elyvilon_divine_vigour();
void elyvilon_remove_divine_vigour();

bool vehumet_supports_spell(ESpellType spell);

void trog_do_trogs_hand(int power);
void trog_remove_trogs_hand();

string yred_cannot_light_torch_reason();
bool yred_light_the_torch();
void yred_end_conquest();
int yred_get_torch_power();
bool yred_torch_is_raised();
void yred_feed_torch(const Monster* mons);
void yred_fathomless_shackles_effect(int delay);
int yred_get_bound_soul_hp(EMonsterType mt, bool estimate_only = false);
bool yred_can_bind_soul(Monster* mon);
void yred_make_bound_soul(Monster* mon, bool force_hostile = false);
void yred_make_blasphemy();
void yred_end_blasphemy();

bool kiku_gift_capstone_spells();

bool fedhas_passthrough_class(const EMonsterType mc);
bool fedhas_passthrough(const Monster* target);
bool fedhas_passthrough(const MonsterInfo* target);

void lugonu_bend_space();

void cheibriados_time_bend(int pow);
void cheibriados_temporal_distortion();
int slouch_damage_for_speed(int mon_speed = 10, int MonEnergyUsage = 10,
                            int jerk_num = 1, int jerk_denom = 1);
int slouch_damage(Monster *victim);
bool is_slouchable(Vector2Int where);
ESpret cheibriados_slouch(bool fail);
void cheibriados_time_step(int pow);

void ashenzari_offer_new_curse();
bool ashenzari_curse_item();
bool ashenzari_uncurse_item();
string desc_curse_skills(const CrawlStoreValue& curse);
string curse_abbr(const CrawlStoreValue& curse);
string curse_name(const CrawlStoreValue& curse);
const vector<ESkillType>& curse_skills(const CrawlStoreValue& curse);

bool can_convert_to_beogh();
void announce_beogh_conversion_offer();
void spare_beogh_convert();
bool mons_is_blood_for_blood_orc(const Monster& mon);
void beogh_blood_for_blood();
void beogh_blood_for_blood_tick(int delay);
void beogh_end_blood_for_blood();
void beogh_ally_healing();
bool beogh_cancel_leaving_floor();

void beogh_increase_orcification();

void dithmenos_change_shadow_appearance(Monster& shadow, int dur);
string dithmenos_cannot_shadowslip_reason();
ESpret dithmenos_shadowslip(bool fail);
ESpret dithmenos_nightfall(bool fail);
bool valid_marionette_spell(ESpellType spell);
void dithmenos_cache_marionette_viability();
string dithmenos_cannot_marionette_reason();
ESpret dithmenos_marionette(Monster& target, bool fail);

bool gozag_setup_potion_petition(bool quiet = false);
bool gozag_potion_petition();
int gozag_price_for_shop(bool max = false);
bool gozag_setup_call_merchant(bool quiet = false);
bool gozag_call_merchant();
EBranchType gozag_fixup_branch(EBranchType branch);
int gozag_type_bribable(EMonsterType type);
bool gozag_branch_bribable(EBranchType branch);
void gozag_deduct_bribe(EBranchType br, int amount);
bool gozag_check_bribe_branch(bool quiet = false);
bool gozag_bribe_branch();

DiceDef qazlal_upheaval_damage(bool allow_random = true);
ESpret qazlal_upheaval(Vector2Int target, bool quiet = false,
                           bool fail = false, dist *player_target=nullptr);
vector<Vector2Int> find_elemental_targets();
ESpret qazlal_elemental_force(bool fail);
ESpret qazlal_disaster_area(bool fail);

void init_sac_index();
int get_sacrifice_piety(EAbilityType sac, bool include_skill = true);
void ru_offer_new_sacrifices();
string ru_sac_text(EAbilityType sac);
string ru_sacrifice_description(EAbilityType sac);
bool ru_do_sacrifice(EAbilityType sac);
bool ru_reject_sacrifices(bool forced_rejection = false);
void ru_reset_sacrifice_timer(bool clear_timer = false,
                              bool faith_penalty = false);
bool will_ru_retaliate();
void ru_do_retribution(Monster* mons, int damage);
void ru_draw_out_power();
DiceDef ru_power_leap_damage(bool allow_random = true);
bool ru_power_leap();
int cell_has_valid_target(Vector2Int where);
int apocalypse_die_size(bool allow_random = true);
bool ru_apocalypse();
string ru_sacrifice_vector(EAbilityType sac);

DiceDef uskayaw_stomp_extra_damage(bool allow_random = true);
bool uskayaw_stomp();
bool uskayaw_line_pass();
ESpret uskayaw_grand_finale(bool fail);

bool hepliaklqana_choose_ancestor_type(int ancestor_type);
ESpret hepliaklqana_idealise(bool fail);
ESpret hepliaklqana_transference(bool fail);
void hepliaklqana_choose_identity();

bool wu_jian_can_wall_jump_in_principle(const Vector2Int& target);
bool wu_jian_can_wall_jump(const Vector2Int& target, string &error_ret);
bool wu_jian_do_wall_jump(Vector2Int targ);
ESpret wu_jian_wall_jump_ability();
void wu_jian_heavenly_storm();

bool okawaru_duel_active();
ESpret okawaru_duel(const Vector2Int& target, bool fail);
void okawaru_duel_healing();
void okawaru_end_duel(bool kicked_out = false);
void okawaru_remove_heroism();
void okawaru_remove_finesse();

vector<Vector2Int> find_slimeable_walls();
ESpret jiyva_oozemancy(bool fail);
void jiyva_end_oozemancy();

int makhleb_get_atrocity_stacks();
void makhleb_setup_destruction_beam(Bolt& beam, int power, bool signature_only);
ESpret makhleb_unleash_destruction(int power, Bolt& beam, bool fail);
ESpret makhleb_scouring_destruction(int power, Bolt& beam, bool fail);
void makhleb_infernal_servant();
void makhleb_inscribe_mark(EMutationType mark);
ESpret makhleb_infernal_legion(bool fail);
void makhleb_infernal_legion_tick(int delay);
void makhleb_vessel_of_slaughter();

void makhleb_enter_crucible_of_flesh(int debt);
void makhleb_handle_crucible_of_flesh();
void makhleb_crucible_kill(Monster& victim);

void simulate_time_passing(int turns);
