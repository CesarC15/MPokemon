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
/* Clause INITIALISATION */
void MPokemon__INITIALISATION(void)
{
    
    {
        int32_t kk;
        
        MPokemon__energy_played = false;
        MPokemon__current_turn = MPokemon__P1;
        MPokemon__can_play = true;
        MPokemon__game_ended = false;
        MPokemon__phase = MPokemon__SHUFFLING;
        MPokemon__supporter_played = false;
        MPokemon__retreated = false;
        MPokemon__points[MPokemon__P1] = 0;
        MPokemon__points[MPokemon__P2] = 0;
        MPokemon__player_deck_len[MPokemon__P1] = 0;
        MPokemon__player_deck_len[MPokemon__P2] = 0;
        MPokemon__player_hand_len[MPokemon__P1] = 0;
        MPokemon__player_hand_len[MPokemon__P2] = 0;
        MPokemon__newly_placed[MPokemon__ACTIVE_P1] = false;
        MPokemon__newly_placed[MPokemon__BENCH1_P1] = false;
        MPokemon__newly_placed[MPokemon__BENCH2_P1] = false;
        MPokemon__newly_placed[MPokemon__BENCH3_P1] = false;
        MPokemon__newly_placed[MPokemon__ACTIVE_P2] = false;
        MPokemon__newly_placed[MPokemon__BENCH1_P2] = false;
        MPokemon__newly_placed[MPokemon__BENCH2_P2] = false;
        MPokemon__newly_placed[MPokemon__BENCH3_P2] = false;
        MPokemon__has_pokemon[MPokemon__ACTIVE_P1] = false;
        MPokemon__has_pokemon[MPokemon__BENCH1_P1] = false;
        MPokemon__has_pokemon[MPokemon__BENCH2_P1] = false;
        MPokemon__has_pokemon[MPokemon__BENCH3_P1] = false;
        MPokemon__has_pokemon[MPokemon__ACTIVE_P2] = false;
        MPokemon__has_pokemon[MPokemon__BENCH1_P2] = false;
        MPokemon__has_pokemon[MPokemon__BENCH2_P2] = false;
        MPokemon__has_pokemon[MPokemon__BENCH3_P2] = false;
        MPokemon__field_pokemon[MPokemon__ACTIVE_P1] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[MPokemon__BENCH1_P1] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[MPokemon__BENCH2_P1] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[MPokemon__BENCH3_P1] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[MPokemon__ACTIVE_P2] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[MPokemon__BENCH1_P2] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[MPokemon__BENCH2_P2] = MPokemon__PIKACHU;
        MPokemon__field_pokemon[MPokemon__BENCH3_P2] = MPokemon__PIKACHU;
        MPokemon__field_health[MPokemon__ACTIVE_P1] = 0;
        MPokemon__field_health[MPokemon__BENCH1_P1] = 0;
        MPokemon__field_health[MPokemon__BENCH2_P1] = 0;
        MPokemon__field_health[MPokemon__BENCH3_P1] = 0;
        MPokemon__field_health[MPokemon__ACTIVE_P2] = 0;
        MPokemon__field_health[MPokemon__BENCH1_P2] = 0;
        MPokemon__field_health[MPokemon__BENCH2_P2] = 0;
        MPokemon__field_health[MPokemon__BENCH3_P2] = 0;
        MPokemon__energy_count[MPokemon__ACTIVE_P1] = 0;
        MPokemon__energy_count[MPokemon__BENCH1_P1] = 0;
        MPokemon__energy_count[MPokemon__BENCH2_P1] = 0;
        MPokemon__energy_count[MPokemon__BENCH3_P1] = 0;
        MPokemon__energy_count[MPokemon__ACTIVE_P2] = 0;
        MPokemon__energy_count[MPokemon__BENCH1_P2] = 0;
        MPokemon__energy_count[MPokemon__BENCH2_P2] = 0;
        MPokemon__energy_count[MPokemon__BENCH3_P2] = 0;
        kk = 0;
        while((kk) <= (MPokemon__DECK_SIZE))
        {
            MPokemon__player_deck_arr[MPokemon__P1][kk] = MPokemon__PIKACHU;
            MPokemon__player_deck_arr[MPokemon__P2][kk] = MPokemon__PIKACHU;
            MPokemon__player_hand_arr[MPokemon__P1][kk] = MPokemon__PIKACHU;
            MPokemon__player_hand_arr[MPokemon__P2][kk] = MPokemon__PIKACHU;
            kk = kk+1;
        }
        kk = 0;
        while((kk) <= (MPokemon__DECK_SIZE))
        {
            MPokemon__energy_arr[MPokemon__ACTIVE_P1][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[MPokemon__BENCH1_P1][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[MPokemon__BENCH2_P1][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[MPokemon__BENCH3_P1][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[MPokemon__ACTIVE_P2][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[MPokemon__BENCH1_P2][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[MPokemon__BENCH2_P2][kk] = MPokemon__COLORLESS;
            MPokemon__energy_arr[MPokemon__BENCH3_P2][kk] = MPokemon__COLORLESS;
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

void MPokemon__set_deck(MPokemon__PLAYERS pp, int32_t ii)
{
    if(ii == 1)
    {
        MPokemon__player_deck_arr[pp][1] = MPokemon__CHARMANDER;
        MPokemon__player_deck_arr[pp][2] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][3] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][4] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][5] = MPokemon__CHARMELEON;
        MPokemon__player_deck_arr[pp][6] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][7] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][8] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][9] = MPokemon__CHARIZARD;
        MPokemon__player_deck_arr[pp][10] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][11] = MPokemon__CHARMANDER;
        MPokemon__player_deck_arr[pp][12] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][13] = MPokemon__FLAREON;
        MPokemon__player_deck_arr[pp][14] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][15] = MPokemon__CHARMELEON;
        MPokemon__player_deck_arr[pp][16] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][17] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][18] = MPokemon__EEVEE;
        MPokemon__player_deck_arr[pp][19] = MPokemon__CHARMANDER;
        MPokemon__player_deck_arr[pp][20] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][21] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][22] = MPokemon__CHARIZARD;
        MPokemon__player_deck_arr[pp][23] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][24] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][25] = MPokemon__CHARMANDER;
        MPokemon__player_deck_arr[pp][26] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][27] = MPokemon__FIRE_ENERGY;
        MPokemon__player_deck_arr[pp][28] = MPokemon__CHARMELEON;
        MPokemon__player_deck_arr[pp][29] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][30] = MPokemon__FIRE_ENERGY;
    }
    else if(ii == 2)
    {
        MPokemon__player_deck_arr[pp][1] = MPokemon__SQUIRTLE;
        MPokemon__player_deck_arr[pp][2] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][3] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][4] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][5] = MPokemon__WARTORTLE;
        MPokemon__player_deck_arr[pp][6] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][7] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][8] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][9] = MPokemon__BLASTOISE;
        MPokemon__player_deck_arr[pp][10] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][11] = MPokemon__EEVEE;
        MPokemon__player_deck_arr[pp][12] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][13] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][14] = MPokemon__SQUIRTLE;
        MPokemon__player_deck_arr[pp][15] = MPokemon__SNORLAX;
        MPokemon__player_deck_arr[pp][16] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][17] = MPokemon__WARTORTLE;
        MPokemon__player_deck_arr[pp][18] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][19] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][20] = MPokemon__VAPOREON;
        MPokemon__player_deck_arr[pp][21] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][22] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][23] = MPokemon__SQUIRTLE;
        MPokemon__player_deck_arr[pp][24] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][25] = MPokemon__BLASTOISE;
        MPokemon__player_deck_arr[pp][26] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][27] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][28] = MPokemon__WARTORTLE;
        MPokemon__player_deck_arr[pp][29] = MPokemon__WATER_ENERGY;
        MPokemon__player_deck_arr[pp][30] = MPokemon__WATER_ENERGY;
    }
    else if(ii == 3)
    {
        MPokemon__player_deck_arr[pp][1] = MPokemon__BULBASAUR;
        MPokemon__player_deck_arr[pp][2] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][3] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][4] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][5] = MPokemon__IVYSAUR;
        MPokemon__player_deck_arr[pp][6] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][7] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][8] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][9] = MPokemon__VENUSAUR;
        MPokemon__player_deck_arr[pp][10] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][11] = MPokemon__SNORLAX;
        MPokemon__player_deck_arr[pp][12] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][13] = MPokemon__BULBASAUR;
        MPokemon__player_deck_arr[pp][14] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][15] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][16] = MPokemon__IVYSAUR;
        MPokemon__player_deck_arr[pp][17] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][18] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][19] = MPokemon__BULBASAUR;
        MPokemon__player_deck_arr[pp][20] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][21] = MPokemon__SNORLAX;
        MPokemon__player_deck_arr[pp][22] = MPokemon__VENUSAUR;
        MPokemon__player_deck_arr[pp][23] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][24] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][25] = MPokemon__BULBASAUR;
        MPokemon__player_deck_arr[pp][26] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][27] = MPokemon__GRASS_ENERGY;
        MPokemon__player_deck_arr[pp][28] = MPokemon__IVYSAUR;
        MPokemon__player_deck_arr[pp][29] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][30] = MPokemon__GRASS_ENERGY;
    }
    else
    {
        MPokemon__player_deck_arr[pp][1] = MPokemon__PIKACHU;
        MPokemon__player_deck_arr[pp][2] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][3] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][4] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][5] = MPokemon__RAICHU;
        MPokemon__player_deck_arr[pp][6] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][7] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][8] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][9] = MPokemon__EEVEE;
        MPokemon__player_deck_arr[pp][10] = MPokemon__COLORLESS_ENERGY;
        MPokemon__player_deck_arr[pp][11] = MPokemon__PIKACHU;
        MPokemon__player_deck_arr[pp][12] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][13] = MPokemon__JOLTEON;
        MPokemon__player_deck_arr[pp][14] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][15] = MPokemon__RAICHU;
        MPokemon__player_deck_arr[pp][16] = MPokemon__POTION;
        MPokemon__player_deck_arr[pp][17] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][18] = MPokemon__PIKACHU;
        MPokemon__player_deck_arr[pp][19] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][20] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][21] = MPokemon__EEVEE;
        MPokemon__player_deck_arr[pp][22] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][23] = MPokemon__PIKACHU;
        MPokemon__player_deck_arr[pp][24] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][25] = MPokemon__JOLTEON;
        MPokemon__player_deck_arr[pp][26] = MPokemon__RAICHU;
        MPokemon__player_deck_arr[pp][27] = MPokemon__ELECTRIC_ENERGY;
        MPokemon__player_deck_arr[pp][28] = MPokemon__PROFESSOR_RESEARCH;
        MPokemon__player_deck_arr[pp][29] = MPokemon__PIKACHU;
        MPokemon__player_deck_arr[pp][30] = MPokemon__ELECTRIC_ENERGY;
    }
    MPokemon__player_deck_len[pp] = MPokemon__DECK_SIZE;
}

void MPokemon__victory(MPokemon__PLAYERS pp, MPokemon__PLAYERS *vv)
{
    MPokemon__game_ended = true;
    (*vv) = pp;
}

void MPokemon__shuffle_decks(void)
{
    int32_t kk;
    int32_t lim;
    int32_t idx;
    MPokemon__CARDS c_tmp;
    
    kk = 1;
    while((kk) <= (MPokemon__HAND_SIZE))
    {
        c_tmp = MPokemon__player_deck_arr[MPokemon__P1][kk];
        MPokemon__player_hand_arr[MPokemon__P1][kk] = c_tmp;
        c_tmp = MPokemon__player_deck_arr[MPokemon__P2][kk];
        MPokemon__player_hand_arr[MPokemon__P2][kk] = c_tmp;
        kk = kk+1;
    }
    kk = 1;
    lim = MPokemon__DECK_SIZE-MPokemon__HAND_SIZE;
    while((kk) <= (lim))
    {
        idx = kk+MPokemon__HAND_SIZE;
        c_tmp = MPokemon__player_deck_arr[MPokemon__P1][idx];
        MPokemon__player_deck_arr[MPokemon__P1][kk] = c_tmp;
        c_tmp = MPokemon__player_deck_arr[MPokemon__P2][idx];
        MPokemon__player_deck_arr[MPokemon__P2][kk] = c_tmp;
        kk = kk+1;
    }
    MPokemon__player_hand_len[MPokemon__P1] = MPokemon__HAND_SIZE;
    MPokemon__player_hand_len[MPokemon__P2] = MPokemon__HAND_SIZE;
    MPokemon__player_deck_len[MPokemon__P1] = MPokemon__DECK_SIZE-MPokemon__HAND_SIZE;
    MPokemon__player_deck_len[MPokemon__P2] = MPokemon__DECK_SIZE-MPokemon__HAND_SIZE;
    MPokemon__phase = MPokemon__PLACING_ACTIVE;
}

void MPokemon__place_active(MPokemon__PLAYERS pp, int32_t ii)
{
    MPokemon__FIELD act;
    MPokemon__CARDS pk;
    int32_t hp_val;
    int32_t h_len;
    int32_t kk;
    int32_t idx;
    MPokemon__CARDS next_c;
    
    if(pp == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P1;
    }
    else
    {
        act = MPokemon__ACTIVE_P2;
    }
    pk = MPokemon__player_hand_arr[pp][ii];
    MPokemon__get_card_health(pk, &hp_val);
    MPokemon__has_pokemon[act] = true;
    MPokemon__field_pokemon[act] = pk;
    MPokemon__field_health[act] = hp_val;
    MPokemon__newly_placed[act] = true;
    h_len = MPokemon__player_hand_len[pp];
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

void MPokemon__finish_setup(void)
{
    MPokemon__phase = MPokemon__PLAYING;
}

void MPokemon__end_turn(void)
{
    MPokemon__PLAYERS opp;
    int32_t kk;
    int32_t lim;
    int32_t idx;
    int32_t h_len;
    int32_t d_len;
    MPokemon__CARDS top_c;
    MPokemon__CARDS next_c;
    
    if(MPokemon__current_turn == MPokemon__P1)
    {
        opp = MPokemon__P2;
        MPokemon__newly_placed[MPokemon__ACTIVE_P1] = false;
        MPokemon__newly_placed[MPokemon__BENCH1_P1] = false;
        MPokemon__newly_placed[MPokemon__BENCH2_P1] = false;
        MPokemon__newly_placed[MPokemon__BENCH3_P1] = false;
    }
    else
    {
        opp = MPokemon__P1;
        MPokemon__newly_placed[MPokemon__ACTIVE_P2] = false;
        MPokemon__newly_placed[MPokemon__BENCH1_P2] = false;
        MPokemon__newly_placed[MPokemon__BENCH2_P2] = false;
        MPokemon__newly_placed[MPokemon__BENCH3_P2] = false;
    }
    h_len = MPokemon__player_hand_len[opp];
    d_len = MPokemon__player_deck_len[opp];
    top_c = MPokemon__player_deck_arr[opp][1];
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

void MPokemon__replace_active(MPokemon__FIELD ff)
{
    MPokemon__FIELD act;
    MPokemon__CARDS f_pk;
    int32_t f_hp;
    bool f_np;
    int32_t f_ec;
    int32_t kk;
    int32_t lim;
    MPokemon__TYPES en_t;
    
    if(MPokemon__current_turn == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P2;
    }
    else
    {
        act = MPokemon__ACTIVE_P1;
    }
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

void MPokemon__play_card(int32_t ii, MPokemon__FIELD ff)
{
    MPokemon__CARDS cc;
    MPokemon__CARDS pk_f;
    bool b_en;
    bool b_ba;
    bool b_ev;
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
    MPokemon__CARDS next_c;
    
    cc = MPokemon__player_hand_arr[MPokemon__current_turn][ii];
    MPokemon__get_is_energy(cc, &b_en);
    MPokemon__get_is_basic(cc, &b_ba);
    MPokemon__get_is_evolution(cc, &b_ev);
    if(b_en == true)
    {
        ec = MPokemon__energy_count[ff];
        MPokemon__get_card_energy_type(cc, &e_tp);
        idx = ec+1;
        MPokemon__energy_arr[ff][idx] = e_tp;
        MPokemon__energy_count[ff] = idx;
        MPokemon__energy_played = true;
        h_len = MPokemon__player_hand_len[MPokemon__current_turn];
        kk = ii;
        while((kk) < (h_len))
        {
            idx = kk+1;
            next_c = MPokemon__player_hand_arr[MPokemon__current_turn][idx];
            MPokemon__player_hand_arr[MPokemon__current_turn][kk] = next_c;
            kk = kk+1;
        }
        MPokemon__player_hand_len[MPokemon__current_turn] = h_len-1;
    }
    else if(b_ba == true)
    {
        MPokemon__get_card_health(cc, &hp_new);
        MPokemon__has_pokemon[ff] = true;
        MPokemon__field_pokemon[ff] = cc;
        MPokemon__field_health[ff] = hp_new;
        MPokemon__newly_placed[ff] = true;
        h_len = MPokemon__player_hand_len[MPokemon__current_turn];
        kk = ii;
        while((kk) < (h_len))
        {
            idx = kk+1;
            next_c = MPokemon__player_hand_arr[MPokemon__current_turn][idx];
            MPokemon__player_hand_arr[MPokemon__current_turn][kk] = next_c;
            kk = kk+1;
        }
        MPokemon__player_hand_len[MPokemon__current_turn] = h_len-1;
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
        h_len = MPokemon__player_hand_len[MPokemon__current_turn];
        kk = ii;
        while((kk) < (h_len))
        {
            idx = kk+1;
            next_c = MPokemon__player_hand_arr[MPokemon__current_turn][idx];
            MPokemon__player_hand_arr[MPokemon__current_turn][kk] = next_c;
            kk = kk+1;
        }
        MPokemon__player_hand_len[MPokemon__current_turn] = h_len-1;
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
        h_len = MPokemon__player_hand_len[MPokemon__current_turn];
        kk = ii;
        while((kk) < (h_len))
        {
            idx = kk+1;
            next_c = MPokemon__player_hand_arr[MPokemon__current_turn][idx];
            MPokemon__player_hand_arr[MPokemon__current_turn][kk] = next_c;
            kk = kk+1;
        }
        MPokemon__player_hand_len[MPokemon__current_turn] = h_len-1;
    }
    else
    {
        h_len = MPokemon__player_hand_len[MPokemon__current_turn];
        kk = ii;
        while((kk) < (h_len))
        {
            idx = kk+1;
            next_c = MPokemon__player_hand_arr[MPokemon__current_turn][idx];
            MPokemon__player_hand_arr[MPokemon__current_turn][kk] = next_c;
            kk = kk+1;
        }
        d_len = MPokemon__player_deck_len[MPokemon__current_turn];
        if((d_len) >= (2))
        {
            c1 = MPokemon__player_deck_arr[MPokemon__current_turn][1];
            c2 = MPokemon__player_deck_arr[MPokemon__current_turn][2];
            MPokemon__player_hand_arr[MPokemon__current_turn][h_len] = c1;
            idx = h_len+1;
            MPokemon__player_hand_arr[MPokemon__current_turn][idx] = c2;
            kk = 1;
            lim = d_len-2;
            while((kk) <= (lim))
            {
                idx = kk+2;
                next_c = MPokemon__player_deck_arr[MPokemon__current_turn][idx];
                MPokemon__player_deck_arr[MPokemon__current_turn][kk] = next_c;
                kk = kk+1;
            }
            MPokemon__player_deck_len[MPokemon__current_turn] = d_len-2;
            MPokemon__player_hand_len[MPokemon__current_turn] = h_len+1;
            MPokemon__supporter_played = true;
        }
        else if(d_len == 1)
        {
            c1 = MPokemon__player_deck_arr[MPokemon__current_turn][1];
            MPokemon__player_hand_arr[MPokemon__current_turn][h_len] = c1;
            MPokemon__player_deck_len[MPokemon__current_turn] = 0;
            MPokemon__player_hand_len[MPokemon__current_turn] = h_len;
            MPokemon__supporter_played = true;
        }
        else
        {
            MPokemon__player_hand_len[MPokemon__current_turn] = h_len-1;
            MPokemon__supporter_played = true;
        }
    }
}

void MPokemon__attack(void)
{
    MPokemon__FIELD act;
    MPokemon__FIELD def;
    MPokemon__CARDS pk_act;
    MPokemon__CARDS pk_def;
    MPokemon__TYPES t_act;
    MPokemon__TYPES t_def;
    int32_t dmg;
    int32_t def_hp;
    int32_t pts;
    
    if(MPokemon__current_turn == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P1;
        def = MPokemon__ACTIVE_P2;
    }
    else
    {
        act = MPokemon__ACTIVE_P2;
        def = MPokemon__ACTIVE_P1;
    }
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
        pts = MPokemon__points[MPokemon__current_turn];
        MPokemon__points[MPokemon__current_turn] = pts+1;
    }
    else
    {
        MPokemon__field_health[def] = def_hp-dmg;
    }
}

void MPokemon__retreat(MPokemon__FIELD ff)
{
    MPokemon__FIELD act;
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
    
    if(MPokemon__current_turn == MPokemon__P1)
    {
        act = MPokemon__ACTIVE_P1;
    }
    else
    {
        act = MPokemon__ACTIVE_P2;
    }
    pk_act = MPokemon__field_pokemon[act];
    pk_ff = MPokemon__field_pokemon[ff];
    MPokemon__get_card_retreat_cost(pk_act, &cost);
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

