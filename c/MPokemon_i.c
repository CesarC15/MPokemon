/* WARNING if type checker is not performed, translation could contain errors ! */

#include "MPokemon.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

#define MPokemon__HAND_SIZE 5
#define MPokemon__DECK_SIZE 30
/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static bool MPokemon__newly_placed[8];
static bool MPokemon__energy_played;
static MPokemon__PLAYERS MPokemon__current_turn;
static int32_t MPokemon__points[2];
static bool MPokemon__can_play;
static bool MPokemon__game_ended;
static MPokemon__PHASES MPokemon__phase;
static bool MPokemon__supporter_played;
static bool MPokemon__retreated;
static MPokemon__CARDS MPokemon__player_deck_arr[2][MPokemon__DECK_SIZE+1];
static int32_t MPokemon__player_deck_len[2];
static MPokemon__CARDS MPokemon__player_hand_arr[2][MPokemon__DECK_SIZE+1];
static int32_t MPokemon__player_hand_len[2];
static bool MPokemon__has_pokemon[8];
static MPokemon__CARDS MPokemon__field_pokemon[8];
static int32_t MPokemon__field_health[8];
static MPokemon__TYPES MPokemon__energy_arr[8][MPokemon__DECK_SIZE+1];
static int32_t MPokemon__energy_count[8];
/* Clause LOCAL_OPERATIONS */

static void MPokemon__get_card_health(MPokemon__CARDS pk, int32_t *res);
static void MPokemon__get_card_damage(MPokemon__CARDS pk, int32_t *res);
static void MPokemon__get_card_retreat_cost(MPokemon__CARDS pk, int32_t *res);
static void MPokemon__get_card_type(MPokemon__CARDS pk, MPokemon__TYPES *res);
static void MPokemon__get_card_energy_type(MPokemon__CARDS pk, MPokemon__TYPES *res);
static void MPokemon__get_is_basic(MPokemon__CARDS pk, bool *res);
static void MPokemon__get_is_energy(MPokemon__CARDS pk, bool *res);
static void MPokemon__get_is_evolution(MPokemon__CARDS pk, bool *res);
static void MPokemon__get_pre_evolution(MPokemon__CARDS pk, MPokemon__CARDS *res);
/* Clause INITIALISATION */
void MPokemon__INITIALISATION(void)
{
    
    {
        int32_t kk;
        MPokemon__PLAYERS p1_v;
        MPokemon__PLAYERS p2_v;
        MPokemon__FIELD f_a1;
        MPokemon__FIELD f_b11;
        MPokemon__FIELD f_b21;
        MPokemon__FIELD f_b31;
        MPokemon__FIELD f_a2;
        MPokemon__FIELD f_b12;
        MPokemon__FIELD f_b22;
        MPokemon__FIELD f_b32;
        
        p1_v = MPokemon__P1;
        p2_v = MPokemon__P2;
        f_a1 = MPokemon__ACTIVE_P1;
        f_b11 = MPokemon__BENCH1_P1;
        f_b21 = MPokemon__BENCH2_P1;
        f_b31 = MPokemon__BENCH3_P1;
        f_a2 = MPokemon__ACTIVE_P2;
        f_b12 = MPokemon__BENCH1_P2;
        f_b22 = MPokemon__BENCH2_P2;
        f_b32 = MPokemon__BENCH3_P2;
        MPokemon__energy_played = false;
        MPokemon__current_turn = MPokemon__P1;
        MPokemon__can_play = true;
        MPokemon__game_ended = false;
        MPokemon__phase = MPokemon__SHUFFLING;
        MPokemon__supporter_played = false;
        MPokemon__retreated = false;
        MPokemon__points[p1_v] = 0;
        MPokemon__points[p2_v] = 0;
        MPokemon__player_deck_len[p1_v] = 0;
        MPokemon__player_deck_len[p2_v] = 0;
        MPokemon__player_hand_len[p1_v] = 0;
        MPokemon__player_hand_len[p2_v] = 0;
        MPokemon__newly_placed[f_a1] = false;
        MPokemon__newly_placed[f_b11] = false;
        MPokemon__newly_placed[f_b21] = false;
        MPokemon__newly_placed[f_b31] = false;
        MPokemon__newly_placed[f_a2] = false;
        MPokemon__newly_placed[f_b12] = false;
        MPokemon__newly_placed[f_b22] = false;
        MPokemon__newly_placed[f_b32] = false;
        MPokemon__has_pokemon[f_a1] = false;
        MPokemon__has_pokemon[f_b11] = false;
        MPokemon__has_pokemon[f_b21] = false;
        MPokemon__has_pokemon[f_b31] = false;
        MPokemon__has_pokemon[f_a2] = false;
        MPokemon__has_pokemon[f_b12] = false;
        MPokemon__has_pokemon[f_b22] = false;
        MPokemon__has_pokemon[f_b32] = false;
        MPokemon__field_pokemon[f_a1] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[f_b11] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[f_b21] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[f_b31] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[f_a2] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[f_b12] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[f_b22] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[f_b32] = MPokemon__PIKACHU;
        MPokemon__field_health[f_a1] = 0;
        MPokemon__field_health[f_b11] = 0;
        MPokemon__field_health[f_b21] = 0;
        MPokemon__field_health[f_b31] = 0;
        MPokemon__field_health[f_a2] = 0;
        MPokemon__field_health[f_b12] = 0;
        MPokemon__field_health[f_b22] = 0;
        MPokemon__field_health[f_b32] = 0;
        MPokemon__energy_count[f_a1] = 0;
        MPokemon__energy_count[f_b11] = 0;
        MPokemon__energy_count[f_b21] = 0;
        MPokemon__energy_count[f_b31] = 0;
        MPokemon__energy_count[f_a2] = 0;
        MPokemon__energy_count[f_b12] = 0;
        MPokemon__energy_count[f_b22] = 0;
        MPokemon__energy_count[f_b32] = 0;
        kk = 0;
        while((kk) <= (MPokemon__DECK_SIZE))
        {
            MPokemon__player_deck_arr[p1_v][kk] = MPokemon__PIKACHU;
            MPokemon__player_deck_arr[p2_v][kk] = MPokemon__PIKACHU;
            MPokemon__player_hand_arr[p1_v][kk] = MPokemon__PIKACHU;
            MPokemon__player_hand_arr[p2_v][kk] = MPokemon__PIKACHU;
            kk = kk+1;
        }
        kk = 0;
        while((kk) <= (MPokemon__DECK_SIZE))
        {
            MPokemon__energy_arr[f_a1][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[f_b11][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[f_b21][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[f_b31][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[f_a2][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[f_b12][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[f_b22][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[f_b32][kk] = MPokemon__COLORLESS;
            kk = kk+1;
        }
    }
}

/* Clause OPERATIONS */

void MPokemon__get_card_health(MPokemon__CARDS pk, int32_t *res)
{
    if((((pk == MPokemon__CHARMANDER) ||
            (pk == MPokemon__SQUIRTLE)) ||
        (pk == MPokemon__BULBASAUR)) ||
    (pk == MPokemon__PIKACHU))
    {
        (*res) = 60;
    }
    else if(((pk == MPokemon__CHARMELEON) ||
        (pk == MPokemon__WARTORTLE)) ||
    (pk == MPokemon__IVYSAUR))
    {
        (*res) = 90;
    }
    else if((pk == MPokemon__CHARIZARD) ||
    (pk == MPokemon__BLASTOISE))
    {
        (*res) = 150;
    }
    else if(pk == MPokemon__VENUSAUR)
    {
        (*res) = 160;
    }
    else if(((pk == MPokemon__RAICHU) ||
        (pk == MPokemon__SNORLAX)) ||
    (pk == MPokemon__FLAREON))
    {
        (*res) = 120;
    }
    else if(pk == MPokemon__EEVEE)
    {
        (*res) = 50;
    }
    else if(pk == MPokemon__VAPOREON)
    {
        (*res) = 130;
    }
    else if(pk == MPokemon__JOLTEON)
    {
        (*res) = 110;
    }
    else
    {
        (*res) = 0;
    }
}

void MPokemon__get_card_damage(MPokemon__CARDS pk, int32_t *res)
{
    if((pk == MPokemon__CHARMANDER) ||
    (pk == MPokemon__PIKACHU))
    {
        (*res) = 30;
    }
    else if((pk == MPokemon__CHARMELEON) ||
    (pk == MPokemon__IVYSAUR))
    {
        (*res) = 50;
    }
    else if(((pk == MPokemon__CHARIZARD) ||
        (pk == MPokemon__VENUSAUR)) ||
    (pk == MPokemon__JOLTEON))
    {
        (*res) = 100;
    }
    else if(((pk == MPokemon__SQUIRTLE) ||
        (pk == MPokemon__BULBASAUR)) ||
    (pk == MPokemon__EEVEE))
    {
        (*res) = 20;
    }
    else if(pk == MPokemon__WARTORTLE)
    {
        (*res) = 60;
    }
    else if(((pk == MPokemon__BLASTOISE) ||
        (pk == MPokemon__RAICHU)) ||
    (pk == MPokemon__FLAREON))
    {
        (*res) = 90;
    }
    else if((pk == MPokemon__SNORLAX) ||
    (pk == MPokemon__VAPOREON))
    {
        (*res) = 80;
    }
    else
    {
        (*res) = 0;
    }
}

void MPokemon__get_card_retreat_cost(MPokemon__CARDS pk, int32_t *res)
{
    if(((((((pk == MPokemon__CHARMANDER) ||
                        (pk == MPokemon__CHARMELEON)) ||
                    (pk == MPokemon__IVYSAUR)) ||
                (pk == MPokemon__RAICHU)) ||
            (pk == MPokemon__VAPOREON)) ||
        (pk == MPokemon__FLAREON)) ||
    (pk == MPokemon__JOLTEON))
    {
        (*res) = 2;
    }
    else if(((((pk == MPokemon__CHARIZARD) ||
                (pk == MPokemon__WARTORTLE)) ||
            (pk == MPokemon__BLASTOISE)) ||
        (pk == MPokemon__VENUSAUR)) ||
    (pk == MPokemon__SNORLAX))
    {
        (*res) = 3;
    }
    else if((((pk == MPokemon__SQUIRTLE) ||
            (pk == MPokemon__BULBASAUR)) ||
        (pk == MPokemon__PIKACHU)) ||
    (pk == MPokemon__EEVEE))
    {
        (*res) = 1;
    }
    else
    {
        (*res) = 0;
    }
}

void MPokemon__get_card_type(MPokemon__CARDS pk, MPokemon__TYPES *res)
{
    if((((pk == MPokemon__CHARMANDER) ||
            (pk == MPokemon__CHARMELEON)) ||
        (pk == MPokemon__CHARIZARD)) ||
    (pk == MPokemon__FLAREON))
    {
        (*res) = MPokemon__FIRE;
    }
    else if((((pk == MPokemon__SQUIRTLE) ||
            (pk == MPokemon__WARTORTLE)) ||
        (pk == MPokemon__BLASTOISE)) ||
    (pk == MPokemon__VAPOREON))
    {
        (*res) = MPokemon__WATER;
    }
    else if(((pk == MPokemon__BULBASAUR) ||
        (pk == MPokemon__IVYSAUR)) ||
    (pk == MPokemon__VENUSAUR))
    {
        (*res) = MPokemon__GRASS;
    }
    else if(((pk == MPokemon__PIKACHU) ||
        (pk == MPokemon__RAICHU)) ||
    (pk == MPokemon__JOLTEON))
    {
        (*res) = MPokemon__ELECTRIC;
    }
    else
    {
        (*res) = MPokemon__COLORLESS;
    }
}

void MPokemon__get_card_energy_type(MPokemon__CARDS pk, MPokemon__TYPES *res)
{
    if(pk == MPokemon__FIRE_ENERGY)
    {
        (*res) = MPokemon__FIRE;
    }
    else if(pk == MPokemon__WATER_ENERGY)
    {
        (*res) = MPokemon__WATER;
    }
    else if(pk == MPokemon__GRASS_ENERGY)
    {
        (*res) = MPokemon__GRASS;
    }
    else if(pk == MPokemon__ELECTRIC_ENERGY)
    {
        (*res) = MPokemon__ELECTRIC;
    }
    else
    {
        (*res) = MPokemon__COLORLESS;
    }
}

void MPokemon__get_is_basic(MPokemon__CARDS pk, bool *res)
{
    if((((((pk == MPokemon__CHARMANDER) ||
                    (pk == MPokemon__SQUIRTLE)) ||
                (pk == MPokemon__BULBASAUR)) ||
            (pk == MPokemon__PIKACHU)) ||
        (pk == MPokemon__SNORLAX)) ||
    (pk == MPokemon__EEVEE))
    {
        (*res) = true;
    }
    else
    {
        (*res) = false;
    }
}

void MPokemon__get_is_energy(MPokemon__CARDS pk, bool *res)
{
    if(((((pk == MPokemon__FIRE_ENERGY) ||
                (pk == MPokemon__WATER_ENERGY)) ||
            (pk == MPokemon__GRASS_ENERGY)) ||
        (pk == MPokemon__ELECTRIC_ENERGY)) ||
    (pk == MPokemon__COLORLESS_ENERGY))
    {
        (*res) = true;
    }
    else
    {
        (*res) = false;
    }
}

void MPokemon__get_is_evolution(MPokemon__CARDS pk, bool *res)
{
    if((((((((((pk == MPokemon__CHARMELEON) ||
                                    (pk == MPokemon__CHARIZARD)) ||
                                (pk == MPokemon__WARTORTLE)) ||
                            (pk == MPokemon__BLASTOISE)) ||
                        (pk == MPokemon__IVYSAUR)) ||
                    (pk == MPokemon__VENUSAUR)) ||
                (pk == MPokemon__RAICHU)) ||
            (pk == MPokemon__VAPOREON)) ||
        (pk == MPokemon__FLAREON)) ||
    (pk == MPokemon__JOLTEON))
    {
        (*res) = true;
    }
    else
    {
        (*res) = false;
    }
}

void MPokemon__get_pre_evolution(MPokemon__CARDS pk, MPokemon__CARDS *res)
{
    if(pk == MPokemon__CHARMELEON)
    {
        (*res) = MPokemon__CHARMANDER;
    }
    else if(pk == MPokemon__CHARIZARD)
    {
        (*res) = MPokemon__CHARMELEON;
    }
    else if(pk == MPokemon__WARTORTLE)
    {
        (*res) = MPokemon__SQUIRTLE;
    }
    else if(pk == MPokemon__BLASTOISE)
    {
        (*res) = MPokemon__WARTORTLE;
    }
    else if(pk == MPokemon__IVYSAUR)
    {
        (*res) = MPokemon__BULBASAUR;
    }
    else if(pk == MPokemon__VENUSAUR)
    {
        (*res) = MPokemon__IVYSAUR;
    }
    else if(pk == MPokemon__RAICHU)
    {
        (*res) = MPokemon__PIKACHU;
    }
    else if(((pk == MPokemon__VAPOREON) ||
        (pk == MPokemon__FLAREON)) ||
    (pk == MPokemon__JOLTEON))
    {
        (*res) = MPokemon__EEVEE;
    }
    else
    {
        (*res) = pk;
    }
}

void MPokemon__set_deck(MPokemon__PLAYERS pp, int32_t ii)
{
    int32_t d_len;
    int32_t h_len;
    int32_t k1;
    int32_t k2;
    int32_t k3;
    int32_t k4;
    int32_t k5;
    int32_t k6;
    int32_t k7;
    int32_t k8;
    int32_t k9;
    int32_t k10;
    int32_t k11;
    int32_t k12;
    int32_t k13;
    int32_t k14;
    int32_t k15;
    int32_t k16;
    int32_t k17;
    int32_t k18;
    int32_t k19;
    int32_t k20;
    int32_t k21;
    int32_t k22;
    int32_t k23;
    int32_t k24;
    int32_t k25;
    int32_t k26;
    int32_t k27;
    int32_t k28;
    int32_t k29;
    int32_t k30;
    
    k1 = 1;
    k2 = 2;
    k3 = 3;
    k4 = 4;
    k5 = 5;
    k6 = 6;
    k7 = 7;
    k8 = 8;
    k9 = 9;
    k10 = 10;
    k11 = 11;
    k12 = 12;
    k13 = 13;
    k14 = 14;
    k15 = 15;
    k16 = 16;
    k17 = 17;
    k18 = 18;
    k19 = 19;
    k20 = 20;
    k21 = 21;
    k22 = 22;
    k23 = 23;
    k24 = 24;
    k25 = 25;
    k26 = 26;
    k27 = 27;
    k28 = 28;
    k29 = 29;
    k30 = 30;
    d_len = MPokemon__player_deck_len[pp];
    h_len = MPokemon__player_hand_len[pp];
    if((((((ii) >= (1)) &&
                ((ii) <= (4))) &&
            ((d_len) < (MPokemon__DECK_SIZE))) &&
        (h_len == 0)) &&
    (MPokemon__phase == MPokemon__SHUFFLING))
    {
        if(ii == 1)
        {
            MPokemon__player_deck_arr[pp][k1] = MPokemon__CHARMANDER;
            MPokemon__player_deck_arr[pp][k2] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k3] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k4] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k5] = MPokemon__CHARMELEON;
            MPokemon__player_deck_arr[pp][k6] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k7] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k8] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k9] = MPokemon__CHARIZARD;
            MPokemon__player_deck_arr[pp][k10] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k11] = MPokemon__CHARMANDER;
            MPokemon__player_deck_arr[pp][k12] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k13] = MPokemon__FLAREON;
            MPokemon__player_deck_arr[pp][k14] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k15] = MPokemon__CHARMELEON;
            MPokemon__player_deck_arr[pp][k16] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k17] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k18] = MPokemon__EEVEE;
            MPokemon__player_deck_arr[pp][k19] = MPokemon__CHARMANDER;
            MPokemon__player_deck_arr[pp][k20] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k21] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k22] = MPokemon__CHARIZARD;
            MPokemon__player_deck_arr[pp][k23] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k24] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k25] = MPokemon__CHARMANDER;
            MPokemon__player_deck_arr[pp][k26] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k27] = MPokemon__FIRE_ENERGY;
            MPokemon__player_deck_arr[pp][k28] = MPokemon__CHARMELEON;
            MPokemon__player_deck_arr[pp][k29] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k30] = MPokemon__FIRE_ENERGY;
        }
        else if(ii == 2)
        {
            MPokemon__player_deck_arr[pp][k1] = MPokemon__SQUIRTLE;
            MPokemon__player_deck_arr[pp][k2] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k3] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k4] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k5] = MPokemon__WARTORTLE;
            MPokemon__player_deck_arr[pp][k6] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k7] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k8] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k9] = MPokemon__BLASTOISE;
            MPokemon__player_deck_arr[pp][k10] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k11] = MPokemon__EEVEE;
            MPokemon__player_deck_arr[pp][k12] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k13] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k14] = MPokemon__SQUIRTLE;
            MPokemon__player_deck_arr[pp][k15] = MPokemon__SNORLAX;
            MPokemon__player_deck_arr[pp][k16] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k17] = MPokemon__WARTORTLE;
            MPokemon__player_deck_arr[pp][k18] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k19] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k20] = MPokemon__VAPOREON;
            MPokemon__player_deck_arr[pp][k21] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k22] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k23] = MPokemon__SQUIRTLE;
            MPokemon__player_deck_arr[pp][k24] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k25] = MPokemon__BLASTOISE;
            MPokemon__player_deck_arr[pp][k26] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k27] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k28] = MPokemon__WARTORTLE;
            MPokemon__player_deck_arr[pp][k29] = MPokemon__WATER_ENERGY;
            MPokemon__player_deck_arr[pp][k30] = MPokemon__WATER_ENERGY;
        }
        else if(ii == 3)
        {
            MPokemon__player_deck_arr[pp][k1] = MPokemon__BULBASAUR;
            MPokemon__player_deck_arr[pp][k2] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k3] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k4] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k5] = MPokemon__IVYSAUR;
            MPokemon__player_deck_arr[pp][k6] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k7] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k8] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k9] = MPokemon__VENUSAUR;
            MPokemon__player_deck_arr[pp][k10] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k11] = MPokemon__SNORLAX;
            MPokemon__player_deck_arr[pp][k12] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k13] = MPokemon__BULBASAUR;
            MPokemon__player_deck_arr[pp][k14] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k15] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k16] = MPokemon__IVYSAUR;
            MPokemon__player_deck_arr[pp][k17] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k18] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k19] = MPokemon__BULBASAUR;
            MPokemon__player_deck_arr[pp][k20] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k21] = MPokemon__SNORLAX;
            MPokemon__player_deck_arr[pp][k22] = MPokemon__VENUSAUR;
            MPokemon__player_deck_arr[pp][k23] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k24] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k25] = MPokemon__BULBASAUR;
            MPokemon__player_deck_arr[pp][k26] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k27] = MPokemon__GRASS_ENERGY;
            MPokemon__player_deck_arr[pp][k28] = MPokemon__IVYSAUR;
            MPokemon__player_deck_arr[pp][k29] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k30] = MPokemon__GRASS_ENERGY;
        }
        else
        {
            MPokemon__player_deck_arr[pp][k1] = MPokemon__PIKACHU;
            MPokemon__player_deck_arr[pp][k2] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k3] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k4] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k5] = MPokemon__RAICHU;
            MPokemon__player_deck_arr[pp][k6] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k7] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k8] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k9] = MPokemon__EEVEE;
            MPokemon__player_deck_arr[pp][k10] = MPokemon__COLORLESS_ENERGY;
            MPokemon__player_deck_arr[pp][k11] = MPokemon__PIKACHU;
            MPokemon__player_deck_arr[pp][k12] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k13] = MPokemon__JOLTEON;
            MPokemon__player_deck_arr[pp][k14] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k15] = MPokemon__RAICHU;
            MPokemon__player_deck_arr[pp][k16] = MPokemon__POTION;
            MPokemon__player_deck_arr[pp][k17] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k18] = MPokemon__PIKACHU;
            MPokemon__player_deck_arr[pp][k19] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k20] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k21] = MPokemon__EEVEE;
            MPokemon__player_deck_arr[pp][k22] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k23] = MPokemon__PIKACHU;
            MPokemon__player_deck_arr[pp][k24] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k25] = MPokemon__JOLTEON;
            MPokemon__player_deck_arr[pp][k26] = MPokemon__RAICHU;
            MPokemon__player_deck_arr[pp][k27] = MPokemon__ELECTRIC_ENERGY;
            MPokemon__player_deck_arr[pp][k28] = MPokemon__PROFESSOR_RESEARCH;
            MPokemon__player_deck_arr[pp][k29] = MPokemon__PIKACHU;
            MPokemon__player_deck_arr[pp][k30] = MPokemon__ELECTRIC_ENERGY;
        }
        MPokemon__player_deck_len[pp] = MPokemon__DECK_SIZE;
    }
}

void MPokemon__victory(MPokemon__PLAYERS pp, MPokemon__PLAYERS *vv)
{
    MPokemon__PLAYERS opp;
    bool no_pk;
    bool hp_a;
    bool hp_b1;
    bool hp_b2;
    bool hp_b3;
    int32_t pts_pp;
    int32_t opp_dlen;
    MPokemon__FIELD f_a;
    MPokemon__FIELD f_b1;
    MPokemon__FIELD f_b2;
    MPokemon__FIELD f_b3;
    
    opp = MPokemon__P2;
    no_pk = false;
    if(pp == MPokemon__P1)
    {
        opp = MPokemon__P2;
        f_a = MPokemon__ACTIVE_P2;
        f_b1 = MPokemon__BENCH1_P2;
        f_b2 = MPokemon__BENCH2_P2;
        f_b3 = MPokemon__BENCH3_P2;
    }
    else
    {
        opp = MPokemon__P1;
        f_a = MPokemon__ACTIVE_P1;
        f_b1 = MPokemon__BENCH1_P1;
        f_b2 = MPokemon__BENCH2_P1;
        f_b3 = MPokemon__BENCH3_P1;
    }
    hp_a = MPokemon__has_pokemon[f_a];
    hp_b1 = MPokemon__has_pokemon[f_b1];
    hp_b2 = MPokemon__has_pokemon[f_b2];
    hp_b3 = MPokemon__has_pokemon[f_b3];
    if((((hp_a == false) &&
            (hp_b1 == false)) &&
        (hp_b2 == false)) &&
    (hp_b3 == false))
    {
        no_pk = true;
    }
    else
    {
        no_pk = false;
    }
    pts_pp = MPokemon__points[pp];
    opp_dlen = MPokemon__player_deck_len[opp];
    if(((MPokemon__game_ended == false) &&
        (MPokemon__phase == MPokemon__PLAYING)) &&
    (((((pts_pp) >= (3)) ||
                (((pp == MPokemon__current_turn) &&
                        (opp_dlen == 0)))) ||
            (no_pk == true))))
    {
        MPokemon__game_ended = true;
        (*vv) = pp;
    }
}

void MPokemon__shuffle_decks(void)
{
    int32_t kk;
    int32_t lim;
    int32_t idx;
    MPokemon__CARDS c_tmp;
    MPokemon__PLAYERS p1_v;
    MPokemon__PLAYERS p2_v;
    int32_t d1_len;
    int32_t d2_len;
    
    p1_v = MPokemon__P1;
    p2_v = MPokemon__P2;
    d1_len = MPokemon__player_deck_len[p1_v];
    d2_len = MPokemon__player_deck_len[p2_v];
    if(((MPokemon__phase == MPokemon__SHUFFLING) &&
        (d1_len == MPokemon__DECK_SIZE)) &&
    (d2_len == MPokemon__DECK_SIZE))
    {
        kk = 1;
        while((kk) <= (MPokemon__HAND_SIZE))
        {
            c_tmp = MPokemon__player_deck_arr[p1_v][kk];
            MPokemon__player_hand_arr[p1_v][kk] = c_tmp;
            c_tmp = MPokemon__player_deck_arr[p2_v][kk];
            MPokemon__player_hand_arr[p2_v][kk] = c_tmp;
            kk = kk+1;
        }
        kk = 1;
        lim = MPokemon__DECK_SIZE-MPokemon__HAND_SIZE;
        while((kk) <= (lim))
        {
            idx = kk+MPokemon__HAND_SIZE;
            c_tmp = MPokemon__player_deck_arr[p1_v][idx];
            MPokemon__player_deck_arr[p1_v][kk] = c_tmp;
            c_tmp = MPokemon__player_deck_arr[p2_v][idx];
            MPokemon__player_deck_arr[p2_v][kk] = c_tmp;
            kk = kk+1;
        }
        MPokemon__player_hand_len[p1_v] = MPokemon__HAND_SIZE;
        MPokemon__player_hand_len[p2_v] = MPokemon__HAND_SIZE;
        MPokemon__player_deck_len[p1_v] = lim;
        MPokemon__player_deck_len[p2_v] = lim;
        MPokemon__phase = MPokemon__PLACING_ACTIVE;
    }
}

void MPokemon__place_active(MPokemon__PLAYERS pp, int32_t ii)
{
    MPokemon__FIELD act;
    MPokemon__CARDS pk;
    bool b_ba;
    int32_t hp_val;
    int32_t h_len;
    bool has_act;
    int32_t kk;
    int32_t idx;
    MPokemon__CARDS next_c;
    
    act = MPokemon__ACTIVE_P1;
    if(pp == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P1;
    }
    else
    {
        act = MPokemon__ACTIVE_P2;
    }
    h_len = MPokemon__player_hand_len[pp];
    has_act = MPokemon__has_pokemon[act];
    if(((((ii) >= (1)) &&
            ((ii) <= (h_len))) &&
        (MPokemon__phase == MPokemon__PLACING_ACTIVE)) &&
    (has_act == false))
    {
        pk = MPokemon__player_hand_arr[pp][ii];
        MPokemon__get_is_basic(pk, &b_ba);
        if(b_ba == true)
        {
            MPokemon__get_card_health(pk, &hp_val);
            MPokemon__has_pokemon[act] = true;
            MPokemon__field_pokemon[act] = pk;
            MPokemon__field_health[act] = hp_val;
            MPokemon__newly_placed[act] = true;
            kk = ii;
            while((kk) < (h_len))
            {
                idx = kk+1;
                next_c = MPokemon__player_hand_arr[pp][idx];
                MPokemon__player_hand_arr[pp][kk] = next_c;
                kk = kk+1;
            }
            MPokemon__player_hand_len[pp] = h_len-1;
        }
    }
}

void MPokemon__finish_setup(void)
{
    MPokemon__FIELD f_a1;
    MPokemon__FIELD f_a2;
    bool has1;
    bool has2;
    
    f_a1 = MPokemon__ACTIVE_P1;
    f_a2 = MPokemon__ACTIVE_P2;
    has1 = MPokemon__has_pokemon[f_a1];
    has2 = MPokemon__has_pokemon[f_a2];
    if(((MPokemon__phase == MPokemon__PLACING_ACTIVE) &&
        (has1 == true)) &&
    (has2 == true))
    {
        MPokemon__phase = MPokemon__PLAYING;
    }
}

void MPokemon__end_turn(void)
{
    MPokemon__PLAYERS p_cur;
    MPokemon__PLAYERS opp;
    MPokemon__FIELD oact;
    int32_t pts_cur;
    int32_t opp_dlen;
    bool has_oact;
    int32_t kk;
    int32_t lim;
    int32_t idx;
    int32_t k1;
    int32_t h_len;
    int32_t d_len;
    MPokemon__CARDS top_c;
    MPokemon__CARDS next_c;
    MPokemon__FIELD f_a;
    MPokemon__FIELD f_b1;
    MPokemon__FIELD f_b2;
    MPokemon__FIELD f_b3;
    
    p_cur = MPokemon__current_turn;
    opp = MPokemon__P2;
    oact = MPokemon__ACTIVE_P2;
    k1 = 1;
    if(p_cur == MPokemon__P1)
    {
        opp = MPokemon__P2;
        oact = MPokemon__ACTIVE_P2;
        f_a = MPokemon__ACTIVE_P1;
        f_b1 = MPokemon__BENCH1_P1;
        f_b2 = MPokemon__BENCH2_P1;
        f_b3 = MPokemon__BENCH3_P1;
    }
    else
    {
        opp = MPokemon__P1;
        oact = MPokemon__ACTIVE_P1;
        f_a = MPokemon__ACTIVE_P2;
        f_b1 = MPokemon__BENCH1_P2;
        f_b2 = MPokemon__BENCH2_P2;
        f_b3 = MPokemon__BENCH3_P2;
    }
    pts_cur = MPokemon__points[p_cur];
    opp_dlen = MPokemon__player_deck_len[opp];
    has_oact = MPokemon__has_pokemon[oact];
    if(((((MPokemon__game_ended == false) &&
                (MPokemon__phase == MPokemon__PLAYING)) &&
            ((pts_cur) < (3))) &&
        ((opp_dlen) > (0))) &&
    (has_oact == true))
    {
        MPokemon__newly_placed[f_a] = false;
        MPokemon__newly_placed[f_b1] = false;
        MPokemon__newly_placed[f_b2] = false;
        MPokemon__newly_placed[f_b3] = false;
        h_len = MPokemon__player_hand_len[opp];
        d_len = MPokemon__player_deck_len[opp];
        top_c = MPokemon__player_deck_arr[opp][k1];
        idx = h_len+1;
        MPokemon__player_hand_arr[opp][idx] = top_c;
        MPokemon__player_hand_len[opp] = idx;
        kk = 1;
        lim = d_len-1;
        while((kk) <= (lim))
        {
            idx = kk+1;
            next_c = MPokemon__player_deck_arr[opp][idx];
            MPokemon__player_deck_arr[opp][kk] = next_c;
            kk = kk+1;
        }
        MPokemon__player_deck_len[opp] = d_len-1;
        MPokemon__current_turn = opp;
        MPokemon__can_play = true;
        MPokemon__supporter_played = false;
        MPokemon__energy_played = false;
        MPokemon__retreated = false;
    }
}

void MPokemon__replace_active(MPokemon__FIELD ff)
{
    MPokemon__FIELD act;
    bool bench_ok;
    bool has_ff;
    bool has_act;
    MPokemon__CARDS f_pk;
    int32_t f_hp;
    bool f_np;
    int32_t f_ec;
    int32_t kk;
    int32_t lim;
    MPokemon__TYPES en_t;
    
    act = MPokemon__ACTIVE_P2;
    bench_ok = false;
    if(MPokemon__current_turn == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P2;
        if(((ff == MPokemon__BENCH1_P2) ||
            (ff == MPokemon__BENCH2_P2)) ||
        (ff == MPokemon__BENCH3_P2))
        {
            bench_ok = true;
        }
        else
        {
            bench_ok = false;
        }
    }
    else
    {
        act = MPokemon__ACTIVE_P1;
        if(((ff == MPokemon__BENCH1_P1) ||
            (ff == MPokemon__BENCH2_P1)) ||
        (ff == MPokemon__BENCH3_P1))
        {
            bench_ok = true;
        }
        else
        {
            bench_ok = false;
        }
    }
    has_ff = MPokemon__has_pokemon[ff];
    has_act = MPokemon__has_pokemon[act];
    if((((((bench_ok == true) &&
                    (has_ff == true)) &&
                (has_act == false)) &&
            (MPokemon__can_play == false)) &&
        (MPokemon__game_ended == false)) &&
    (MPokemon__phase == MPokemon__PLAYING))
    {
        f_pk = MPokemon__field_pokemon[ff];
        f_hp = MPokemon__field_health[ff];
        f_np = MPokemon__newly_placed[ff];
        f_ec = MPokemon__energy_count[ff];
        MPokemon__has_pokemon[act] = true;
        MPokemon__has_pokemon[ff] = false;
        MPokemon__field_pokemon[act] = f_pk;
        MPokemon__field_health[act] = f_hp;
        MPokemon__field_health[ff] = 0;
        MPokemon__newly_placed[act] = f_np;
        MPokemon__newly_placed[ff] = false;
        MPokemon__energy_count[act] = f_ec;
        MPokemon__energy_count[ff] = 0;
        kk = 1;
        lim = MPokemon__DECK_SIZE-1;
        while((kk) <= (lim))
        {
            en_t = MPokemon__energy_arr[ff][kk];
            MPokemon__energy_arr[act][kk] = en_t;
            kk = kk+1;
        }
    }
}

void MPokemon__play_card(int32_t ii, MPokemon__FIELD ff)
{
    MPokemon__PLAYERS p_cur;
    MPokemon__CARDS cc;
    MPokemon__CARDS pk_f;
    MPokemon__CARDS pre_c;
    bool b_en;
    bool b_ba;
    bool b_ev;
    bool own_ok;
    bool bench_ok;
    MPokemon__FIELD act;
    bool valid;
    bool has_ff;
    bool np_ff;
    int32_t f_hp;
    int32_t max_ec;
    int32_t ec;
    MPokemon__TYPES e_tp;
    int32_t h_len;
    int32_t d_len;
    int32_t hp_new;
    int32_t hp_old;
    int32_t hp_cur;
    int32_t hp_tmp;
    MPokemon__CARDS c1;
    MPokemon__CARDS c2;
    int32_t kk;
    int32_t lim;
    int32_t idx;
    int32_t k1;
    int32_t k2;
    MPokemon__CARDS next_c;
    
    p_cur = MPokemon__current_turn;
    act = MPokemon__ACTIVE_P1;
    own_ok = false;
    bench_ok = false;
    valid = false;
    cc = MPokemon__PIKACHU;
    b_en = false;
    b_ba = false;
    b_ev = false;
    k1 = 1;
    k2 = 2;
    max_ec = MPokemon__DECK_SIZE-1;
    if(p_cur == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P1;
        if((((ff == MPokemon__ACTIVE_P1) ||
                (ff == MPokemon__BENCH1_P1)) ||
            (ff == MPokemon__BENCH2_P1)) ||
        (ff == MPokemon__BENCH3_P1))
        {
            own_ok = true;
        }
        else
        {
            own_ok = false;
        }
        if(((ff == MPokemon__BENCH1_P1) ||
            (ff == MPokemon__BENCH2_P1)) ||
        (ff == MPokemon__BENCH3_P1))
        {
            bench_ok = true;
        }
        else
        {
            bench_ok = false;
        }
    }
    else
    {
        act = MPokemon__ACTIVE_P2;
        if((((ff == MPokemon__ACTIVE_P2) ||
                (ff == MPokemon__BENCH1_P2)) ||
            (ff == MPokemon__BENCH2_P2)) ||
        (ff == MPokemon__BENCH3_P2))
        {
            own_ok = true;
        }
        else
        {
            own_ok = false;
        }
        if(((ff == MPokemon__BENCH1_P2) ||
            (ff == MPokemon__BENCH2_P2)) ||
        (ff == MPokemon__BENCH3_P2))
        {
            bench_ok = true;
        }
        else
        {
            bench_ok = false;
        }
    }
    h_len = MPokemon__player_hand_len[p_cur];
    d_len = MPokemon__player_deck_len[p_cur];
    has_ff = MPokemon__has_pokemon[ff];
    np_ff = MPokemon__newly_placed[ff];
    ec = MPokemon__energy_count[ff];
    f_hp = MPokemon__field_health[ff];
    if(((((((ii) >= (1)) &&
                    ((ii) <= (h_len))) &&
                (own_ok == true)) &&
            (MPokemon__can_play == true)) &&
        (MPokemon__game_ended == false)) &&
    (MPokemon__phase == MPokemon__PLAYING))
    {
        cc = MPokemon__player_hand_arr[p_cur][ii];
        MPokemon__get_is_energy(cc, &b_en);
        MPokemon__get_is_basic(cc, &b_ba);
        MPokemon__get_is_evolution(cc, &b_ev);
        if(b_en == true)
        {
            if(((has_ff == true) &&
                (MPokemon__energy_played == false)) &&
            ((ec) < (max_ec)))
            {
                valid = true;
            }
        }
        else if(b_ba == true)
        {
            if((bench_ok == true) &&
            (has_ff == false))
            {
                valid = true;
            }
        }
        else if(b_ev == true)
        {
            if((has_ff == true) &&
            (np_ff == false))
            {
                pk_f = MPokemon__field_pokemon[ff];
                MPokemon__get_pre_evolution(cc, &pre_c);
                if(pk_f == pre_c)
                {
                    valid = true;
                }
            }
        }
        else if(cc == MPokemon__POTION)
        {
            if((MPokemon__supporter_played == false) &&
            (has_ff == true))
            {
                pk_f = MPokemon__field_pokemon[ff];
                MPokemon__get_card_health(pk_f, &hp_new);
                if((f_hp) < (hp_new))
                {
                    valid = true;
                }
            }
        }
        else
        {
            if(((MPokemon__supporter_played == false) &&
                (ff == act)) &&
            ((d_len) > (0)))
            {
                valid = true;
            }
        }
    }
    if(valid == true)
    {
        if(b_en == true)
        {
            ec = MPokemon__energy_count[ff];
            MPokemon__get_card_energy_type(cc, &e_tp);
            idx = ec+1;
            MPokemon__energy_arr[ff][idx] = e_tp;
            MPokemon__energy_count[ff] = idx;
            MPokemon__energy_played = true;
            h_len = MPokemon__player_hand_len[p_cur];
            kk = ii;
            while((kk) < (h_len))
            {
                idx = kk+1;
                next_c = MPokemon__player_hand_arr[p_cur][idx];
                MPokemon__player_hand_arr[p_cur][kk] = next_c;
                kk = kk+1;
            }
            MPokemon__player_hand_len[p_cur] = h_len-1;
        }
        else if(b_ba == true)
        {
            MPokemon__get_card_health(cc, &hp_new);
            MPokemon__has_pokemon[ff] = true;
            MPokemon__field_pokemon[ff] = cc;
            MPokemon__field_health[ff] = hp_new;
            MPokemon__newly_placed[ff] = true;
            h_len = MPokemon__player_hand_len[p_cur];
            kk = ii;
            while((kk) < (h_len))
            {
                idx = kk+1;
                next_c = MPokemon__player_hand_arr[p_cur][idx];
                MPokemon__player_hand_arr[p_cur][kk] = next_c;
                kk = kk+1;
            }
            MPokemon__player_hand_len[p_cur] = h_len-1;
        }
        else if(b_ev == true)
        {
            pk_f = MPokemon__field_pokemon[ff];
            MPokemon__get_card_health(cc, &hp_new);
            MPokemon__get_card_health(pk_f, &hp_old);
            hp_cur = MPokemon__field_health[ff];
            hp_tmp = hp_new-hp_old;
            MPokemon__field_health[ff] = hp_cur+hp_tmp;
            MPokemon__field_pokemon[ff] = cc;
            MPokemon__newly_placed[ff] = true;
            h_len = MPokemon__player_hand_len[p_cur];
            kk = ii;
            while((kk) < (h_len))
            {
                idx = kk+1;
                next_c = MPokemon__player_hand_arr[p_cur][idx];
                MPokemon__player_hand_arr[p_cur][kk] = next_c;
                kk = kk+1;
            }
            MPokemon__player_hand_len[p_cur] = h_len-1;
        }
        else if(cc == MPokemon__POTION)
        {
            pk_f = MPokemon__field_pokemon[ff];
            MPokemon__get_card_health(pk_f, &hp_new);
            hp_cur = MPokemon__field_health[ff];
            hp_tmp = hp_cur+50;
            if((hp_tmp) < (hp_new))
            {
                MPokemon__field_health[ff] = hp_tmp;
            }
            else
            {
                MPokemon__field_health[ff] = hp_new;
            }
            MPokemon__supporter_played = true;
            h_len = MPokemon__player_hand_len[p_cur];
            kk = ii;
            while((kk) < (h_len))
            {
                idx = kk+1;
                next_c = MPokemon__player_hand_arr[p_cur][idx];
                MPokemon__player_hand_arr[p_cur][kk] = next_c;
                kk = kk+1;
            }
            MPokemon__player_hand_len[p_cur] = h_len-1;
        }
        else
        {
            h_len = MPokemon__player_hand_len[p_cur];
            kk = ii;
            while((kk) < (h_len))
            {
                idx = kk+1;
                next_c = MPokemon__player_hand_arr[p_cur][idx];
                MPokemon__player_hand_arr[p_cur][kk] = next_c;
                kk = kk+1;
            }
            d_len = MPokemon__player_deck_len[p_cur];
            if((d_len) >= (2))
            {
                c1 = MPokemon__player_deck_arr[p_cur][k1];
                c2 = MPokemon__player_deck_arr[p_cur][k2];
                MPokemon__player_hand_arr[p_cur][h_len] = c1;
                idx = h_len+1;
                MPokemon__player_hand_arr[p_cur][idx] = c2;
                kk = 1;
                lim = d_len-2;
                while((kk) <= (lim))
                {
                    idx = kk+2;
                    next_c = MPokemon__player_deck_arr[p_cur][idx];
                    MPokemon__player_deck_arr[p_cur][kk] = next_c;
                    kk = kk+1;
                }
                MPokemon__player_deck_len[p_cur] = d_len-2;
                MPokemon__player_hand_len[p_cur] = h_len+1;
                MPokemon__supporter_played = true;
            }
            else if(d_len == 1)
            {
                c1 = MPokemon__player_deck_arr[p_cur][k1];
                MPokemon__player_hand_arr[p_cur][h_len] = c1;
                MPokemon__player_deck_len[p_cur] = 0;
                MPokemon__player_hand_len[p_cur] = h_len;
                MPokemon__supporter_played = true;
            }
            else
            {
                MPokemon__player_hand_len[p_cur] = h_len-1;
                MPokemon__supporter_played = true;
            }
        }
    }
}

void MPokemon__attack(void)
{
    MPokemon__PLAYERS p_cur;
    MPokemon__FIELD act;
    MPokemon__FIELD def;
    MPokemon__CARDS pk_act;
    MPokemon__CARDS pk_def;
    MPokemon__TYPES t_act;
    MPokemon__TYPES t_def;
    MPokemon__TYPES e_item;
    int32_t dmg;
    int32_t def_hp;
    int32_t pts;
    int32_t pts_cur;
    bool has_act;
    bool has_def;
    int32_t cost;
    int32_t cnt;
    int32_t kk;
    int32_t ecount;
    bool valid;
    
    p_cur = MPokemon__current_turn;
    act = MPokemon__ACTIVE_P1;
    def = MPokemon__ACTIVE_P2;
    valid = false;
    if(p_cur == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P1;
        def = MPokemon__ACTIVE_P2;
    }
    else
    {
        act = MPokemon__ACTIVE_P2;
        def = MPokemon__ACTIVE_P1;
    }
    pts_cur = MPokemon__points[p_cur];
    has_act = MPokemon__has_pokemon[act];
    has_def = MPokemon__has_pokemon[def];
    if((((((MPokemon__can_play == true) &&
                    (MPokemon__game_ended == false)) &&
                (MPokemon__phase == MPokemon__PLAYING)) &&
            ((pts_cur) < (3))) &&
        (has_act == true)) &&
    (has_def == true))
    {
        pk_act = MPokemon__field_pokemon[act];
        MPokemon__get_card_type(pk_act, &t_act);
        MPokemon__get_card_retreat_cost(pk_act, &cost);
        ecount = MPokemon__energy_count[act];
        cnt = 0;
        kk = 1;
        while((kk) <= (ecount))
        {
            e_item = MPokemon__energy_arr[act][kk];
            if(e_item == t_act)
            {
                cnt = cnt+1;
            }
            kk = kk+1;
        }
        if((cnt) >= (cost))
        {
            valid = true;
        }
    }
    if(valid == true)
    {
        pk_act = MPokemon__field_pokemon[act];
        pk_def = MPokemon__field_pokemon[def];
        MPokemon__get_card_type(pk_act, &t_act);
        MPokemon__get_card_type(pk_def, &t_def);
        MPokemon__get_card_damage(pk_act, &dmg);
        if(((((t_def == MPokemon__FIRE) &&
                    (t_act == MPokemon__WATER))) ||
            (((t_def == MPokemon__WATER) &&
                    (t_act == MPokemon__GRASS)))) ||
        (((t_def == MPokemon__GRASS) &&
                (t_act == MPokemon__FIRE))))
        {
            dmg = dmg * 2;
        }
        MPokemon__can_play = false;
        def_hp = MPokemon__field_health[def];
        if((dmg) >= (def_hp))
        {
            MPokemon__has_pokemon[def] = false;
            MPokemon__field_health[def] = 0;
            MPokemon__energy_count[def] = 0;
            MPokemon__newly_placed[def] = false;
            pts = MPokemon__points[p_cur];
            MPokemon__points[p_cur] = pts+1;
        }
        else
        {
            MPokemon__field_health[def] = def_hp-dmg;
        }
    }
}

void MPokemon__retreat(MPokemon__FIELD ff)
{
    MPokemon__FIELD act;
    bool bench_ok;
    bool has_act;
    bool has_ff;
    int32_t ec_act;
    MPokemon__CARDS pk_act;
    MPokemon__CARDS pk_ff;
    int32_t cost;
    MPokemon__CARDS tp;
    int32_t th;
    bool tn;
    int32_t tc;
    int32_t ec_ff;
    int32_t kk;
    int32_t lim;
    MPokemon__TYPES ea;
    MPokemon__TYPES eb;
    
    act = MPokemon__ACTIVE_P1;
    bench_ok = false;
    if(MPokemon__current_turn == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P1;
        if(((ff == MPokemon__BENCH1_P1) ||
            (ff == MPokemon__BENCH2_P1)) ||
        (ff == MPokemon__BENCH3_P1))
        {
            bench_ok = true;
        }
        else
        {
            bench_ok = false;
        }
    }
    else
    {
        act = MPokemon__ACTIVE_P2;
        if(((ff == MPokemon__BENCH1_P2) ||
            (ff == MPokemon__BENCH2_P2)) ||
        (ff == MPokemon__BENCH3_P2))
        {
            bench_ok = true;
        }
        else
        {
            bench_ok = false;
        }
    }
    has_act = MPokemon__has_pokemon[act];
    has_ff = MPokemon__has_pokemon[ff];
    if(((((((bench_ok == true) &&
                        (has_act == true)) &&
                    (has_ff == true)) &&
                (MPokemon__can_play == true)) &&
            (MPokemon__game_ended == false)) &&
        (MPokemon__retreated == false)) &&
    (MPokemon__phase == MPokemon__PLAYING))
    {
        pk_act = MPokemon__field_pokemon[act];
        MPokemon__get_card_retreat_cost(pk_act, &cost);
        ec_act = MPokemon__energy_count[act];
        if((ec_act) >= (cost))
        {
            pk_ff = MPokemon__field_pokemon[ff];
            MPokemon__retreated = true;
            tp = pk_act;
            MPokemon__field_pokemon[act] = pk_ff;
            MPokemon__field_pokemon[ff] = tp;
            th = MPokemon__field_health[act];
            MPokemon__field_health[act] = MPokemon__field_health[ff];
            MPokemon__field_health[ff] = th;
            tn = MPokemon__newly_placed[act];
            MPokemon__newly_placed[act] = MPokemon__newly_placed[ff];
            MPokemon__newly_placed[ff] = tn;
            tc = MPokemon__energy_count[act];
            ec_ff = MPokemon__energy_count[ff];
            MPokemon__energy_count[act] = ec_ff;
            MPokemon__energy_count[ff] = tc-cost;
            kk = 1;
            lim = MPokemon__DECK_SIZE-1;
            while((kk) <= (lim))
            {
                ea = MPokemon__energy_arr[act][kk];
                eb = MPokemon__energy_arr[ff][kk];
                MPokemon__energy_arr[act][kk] = eb;
                MPokemon__energy_arr[ff][kk] = ea;
                kk = kk+1;
            }
        }
    }
}

