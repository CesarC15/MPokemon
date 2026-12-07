#ifndef _MPokemon_h
#define _MPokemon_h

#include <stdint.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */
typedef enum
{
    MPokemon__CHARMANDER,
    MPokemon__CHARMELEON,
    MPokemon__CHARIZARD,
    MPokemon__SQUIRTLE,
    MPokemon__WARTORTLE,
    MPokemon__BLASTOISE,
    MPokemon__BULBASAUR,
    MPokemon__IVYSAUR,
    MPokemon__VENUSAUR,
    MPokemon__PIKACHU,
    MPokemon__RAICHU,
    MPokemon__SNORLAX,
    MPokemon__EEVEE,
    MPokemon__VAPOREON,
    MPokemon__FLAREON,
    MPokemon__JOLTEON,
    MPokemon__FIRE_ENERGY,
    MPokemon__WATER_ENERGY,
    MPokemon__GRASS_ENERGY,
    MPokemon__ELECTRIC_ENERGY,
    MPokemon__COLORLESS_ENERGY,
    MPokemon__POTION,
    MPokemon__PROFESSOR_RESEARCH
    
} MPokemon__CARDS;
#define MPokemon__CARDS__max 23
typedef enum
{
    MPokemon__ACTIVE_P1,
    MPokemon__BENCH1_P1,
    MPokemon__BENCH2_P1,
    MPokemon__BENCH3_P1,
    MPokemon__ACTIVE_P2,
    MPokemon__BENCH1_P2,
    MPokemon__BENCH2_P2,
    MPokemon__BENCH3_P2
    
} MPokemon__FIELD;
#define MPokemon__FIELD__max 8
typedef enum
{
    MPokemon__FIRE,
    MPokemon__WATER,
    MPokemon__GRASS,
    MPokemon__ELECTRIC,
    MPokemon__COLORLESS
    
} MPokemon__TYPES;
#define MPokemon__TYPES__max 5
typedef enum
{
    MPokemon__P1,
    MPokemon__P2
    
} MPokemon__PLAYERS;
#define MPokemon__PLAYERS__max 2
typedef enum
{
    MPokemon__SHUFFLING,
    MPokemon__PLACING_ACTIVE,
    MPokemon__PLAYING
    
} MPokemon__PHASES;
#define MPokemon__PHASES__max 3

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
#define MPokemon__HAND_SIZE 5
#define MPokemon__DECK_SIZE 30
/* Array and record constants */



/* Clause CONCRETE_VARIABLES */

extern void MPokemon__INITIALISATION(void);

/* Clause OPERATIONS */

extern void MPokemon__set_deck(MPokemon__PLAYERS pp, int32_t ii);
extern void MPokemon__victory(MPokemon__PLAYERS pp, MPokemon__PLAYERS *vv);
extern void MPokemon__shuffle_decks(void);
extern void MPokemon__place_active(MPokemon__PLAYERS pp, int32_t ii);
extern void MPokemon__finish_setup(void);
extern void MPokemon__end_turn(void);
extern void MPokemon__replace_active(MPokemon__FIELD ff);
extern void MPokemon__play_card(int32_t ii, MPokemon__FIELD ff);
extern void MPokemon__attack(void);
extern void MPokemon__retreat(MPokemon__FIELD ff);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _MPokemon_h */
