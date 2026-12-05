#ifndef GUARD_CONSTANTS_VARS_H
#define GUARD_CONSTANTS_VARS_H

#define VARS_START 0x4000

// temporary vars
// The first 0x10 vars are temporary--they are cleared every time a map is loaded.
#define TEMP_VARS_START            0x4000
#define VAR_TEMP_0                 (TEMP_VARS_START + 0x0)
#define VAR_TEMP_1                 (TEMP_VARS_START + 0x1)
#define VAR_TEMP_2                 (TEMP_VARS_START + 0x2)
#define VAR_TEMP_3                 (TEMP_VARS_START + 0x3) // Note: Used when the player checks a TV
#define VAR_TEMP_4                 (TEMP_VARS_START + 0x4)
#define VAR_TEMP_5                 (TEMP_VARS_START + 0x5)
#define VAR_TEMP_6                 (TEMP_VARS_START + 0x6)
#define VAR_TEMP_7                 (TEMP_VARS_START + 0x7)
#define VAR_TEMP_8                 (TEMP_VARS_START + 0x8)
#define VAR_TEMP_9                 (TEMP_VARS_START + 0x9)
#define VAR_TEMP_A                 (TEMP_VARS_START + 0xA)
#define VAR_TEMP_B                 (TEMP_VARS_START + 0xB)
#define VAR_TEMP_C                 (TEMP_VARS_START + 0xC)
#define VAR_TEMP_D                 (TEMP_VARS_START + 0xD)
#define VAR_TEMP_E                 (TEMP_VARS_START + 0xE)
#define VAR_TEMP_F                 (TEMP_VARS_START + 0xF)
#define TEMP_VARS_END              VAR_TEMP_F
#define NUM_TEMP_VARS              (TEMP_VARS_END - TEMP_VARS_START + 1)

// object gfx id vars
// These 0x10 vars are used to dynamically control a map object's sprite.
// For example, the rival's sprite id is dynamically set based on the player's gender.
// See VarGetObjectEventGraphicsId().
#define VAR_OBJ_GFX_ID_0           0x4010
#define VAR_OBJ_GFX_ID_1           0x4011
#define VAR_OBJ_GFX_ID_2           0x4012
#define VAR_OBJ_GFX_ID_3           0x4013
#define VAR_OBJ_GFX_ID_4           0x4014
#define VAR_OBJ_GFX_ID_5           0x4015
#define VAR_OBJ_GFX_ID_6           0x4016
#define VAR_OBJ_GFX_ID_7           0x4017
#define VAR_OBJ_GFX_ID_8           0x4018
#define VAR_OBJ_GFX_ID_9           0x4019
#define VAR_OBJ_GFX_ID_A           0x401A
#define VAR_OBJ_GFX_ID_B           0x401B
#define VAR_OBJ_GFX_ID_C           0x401C
#define VAR_OBJ_GFX_ID_D           0x401D
#define VAR_OBJ_GFX_ID_E           0x401E
#define VAR_OBJ_GFX_ID_F           0x401F

#if IS_FRLG

#include "constants/vars_frlg.h"

#else

// general purpose vars
#define VAR_RECYCLE_GOODS                                0x4020
#define VAR_REPEL_STEP_COUNT                             0x4021
#define VAR_ICE_STEP_COUNT                               0x4022
#define VAR_STARTER_MON                                  0x4023 // 0=Treecko, 1=Torchic, 2=Mudkip
#define VAR_MIRAGE_RND_H                                 0x4024 // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_MIRAGE_RND_L                                 0x4025 // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_SECRET_BASE_MAP                              0x4026
#define VAR_CYCLING_ROAD_RECORD_COLLISIONS               0x4027
#define VAR_CYCLING_ROAD_RECORD_TIME_L                   0x4028
#define VAR_CYCLING_ROAD_RECORD_TIME_H                   0x4029
#define VAR_FRIENDSHIP_STEP_COUNTER                      0x402A
#define VAR_POISON_STEP_COUNTER                          0x402B
#define VAR_RESET_RTC_ENABLE                             0x402C
#define VAR_ENIGMA_BERRY_AVAILABLE                       0x402D
#define VAR_WONDER_NEWS_STEP_COUNTER                     0x402E

#define VAR_FRONTIER_MANIAC_FACILITY                     0x402F
#define VAR_FRONTIER_GAMBLER_CHALLENGE                   0x4030
#define VAR_FRONTIER_GAMBLER_SET_CHALLENGE               0x4031
#define VAR_FRONTIER_GAMBLER_AMOUNT_BET                  0x4032
#define VAR_FRONTIER_GAMBLER_STATE                       0x4033

#define VAR_DEOXYS_ROCK_STEP_COUNT                       0x4034
#define VAR_DEOXYS_ROCK_LEVEL                            0x4035
#define VAR_PC_BOX_TO_SEND_MON                           0x4036
#define VAR_ABNORMAL_WEATHER_LOCATION                    0x4037
#define VAR_ABNORMAL_WEATHER_STEP_COUNTER                0x4038
#define VAR_SHOULD_END_ABNORMAL_WEATHER                  0x4039
#define VAR_FARAWAY_ISLAND_STEP_COUNTER                  0x403A
#define VAR_REGICE_STEPS_1                               0x403B
#define VAR_REGICE_STEPS_2                               0x403C
#define VAR_REGICE_STEPS_3                               0x403D
#define VAR_ALTERING_CAVE_WILD_SET                       0x403E
#define VAR_DISTRIBUTE_EON_TICKET                        0x403F // This var is read and written, but is always zero. The only way to obtain the Eon Ticket in Emerald is via Record Mixing
#define VAR_DAYS                                         0x4040
#define VAR_FANCLUB_FAN_COUNTER                          0x4041
#define VAR_FANCLUB_LOSE_FAN_TIMER                       0x4042
#define VAR_DEPT_STORE_FLOOR                             0x4043
#define VAR_TRICK_HOUSE_LEVEL                            0x4044
#define VAR_POKELOT_PRIZE_ITEM                           0x4045
#define VAR_NATIONAL_DEX                                 0x4046
#define VAR_SEEDOT_SIZE_RECORD                           0x4047
#define VAR_ASH_GATHER_COUNT                             0x4048
#define VAR_BIRCH_STATE                                  0x4049
#define VAR_CRUISE_STEP_COUNT                            0x404A
#define VAR_POKELOT_RND1                                 0x404B // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_POKELOT_RND2                                 0x404C // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_POKELOT_PRIZE_PLACE                          0x404D
#define VAR_ROUTE102_STATE                                0x404E // Egg Drop hack: 0 = grunt cutscene not done, 1 = done
#define VAR_LOTAD_SIZE_RECORD                            0x404F
#define VAR_LITTLEROOT_TOWN_STATE                        0x4050
#define VAR_OLDALE_TOWN_STATE                            0x4051
#define VAR_SLATEPORT_EGG_COMMON                           0x4052 // Mart egg hack: Slateport - today's Common pick (0 Dugtrio, 1 Golem, 2 Sandslash)
#define VAR_LAVARIDGE_TOWN_STATE                         0x4053
#define VAR_CURRENT_SECRET_BASE                          0x4054 // was probably allocated for VAR_FALLARBOR_TOWN_STATE at one point
#define VAR_SLATEPORT_EGG_UNCOMMON                         0x4055 // Mart egg hack: Slateport - today's Uncommon pick (0 Donphan, 1 Marowak, 2 Hippowdon)
#define VAR_SLATEPORT_EGG_RARE                             0x4056 // Mart egg hack: Slateport - today's Rare pick (0 Rhyperior, 1 Mamoswine, 2 Gastrodon)
#define VAR_PETALBURG_CITY_STATE                         0x4057
#define VAR_SLATEPORT_CITY_STATE                         0x4058
#define VAR_SLATEPORT_EGG_SUPER                            0x4059 // Mart egg hack: Slateport - 1 if the Baxcalibur egg is in stock today (1-in-20 roll), else 0
#define VAR_RUSTBORO_CITY_STATE                          0x405A
#define VAR_MAUVILLE_EGG_STOCK_DAY                         0x405B // Mart egg hack: Mauville - RTC day count the current egg stock was rolled for
#define VAR_MAUVILLE_EGG_COMMON                            0x405C // Mart egg hack: Mauville - today's Common pick (0 Tentacruel, 1 Kingler, 2 Crawdaunt)
#define VAR_MOSSDEEP_CITY_STATE                          0x405D
#define VAR_SOOTOPOLIS_CITY_STATE                        0x405E
#define VAR_MAUVILLE_EGG_UNCOMMON                          0x405F // Mart egg hack: Mauville - today's Uncommon pick (0 Starmie, 1 Probopass, 2 Steelix)
#define VAR_ROUTE101_STATE                               0x4060
#define VAR_MAUVILLE_EGG_RARE                              0x4061 // Mart egg hack: Mauville - today's Rare pick (0 Omastar, 1 Kabutops, 2 Aerodactyl)
#define VAR_MAUVILLE_EGG_SUPER                             0x4062 // Mart egg hack: Mauville - 1 if the Goodra egg is in stock today (1-in-20 roll), else 0
#define VAR_ROUTE104_STATE                               0x4063
#define VAR_VERDANTURF_EGG_STOCK_DAY                       0x4064 // Mart egg hack: Verdanturf - RTC day count the current egg stock was rolled for
#define VAR_VERDANTURF_EGG_COMMON                          0x4065 // Mart egg hack: Verdanturf - today's Common pick (0 Gyarados, 1 Swampert, 2 Cloyster)
#define VAR_VERDANTURF_EGG_UNCOMMON                        0x4066 // Mart egg hack: Verdanturf - today's Uncommon pick (0 Kingdra, 1 Ludicolo, 2 Sharpedo)
#define VAR_VERDANTURF_EGG_RARE                            0x4067 // Mart egg hack: Verdanturf - today's Rare pick (0 Milotic, 1 Lapras, 2 Walrein)
#define VAR_VERDANTURF_EGG_SUPER                           0x4068 // Mart egg hack: Verdanturf - 1 if the Kommo-O egg is in stock today (1-in-20 roll), else 0
#define VAR_ROUTE110_STATE                               0x4069
#define VAR_FALLARBOR_EGG_STOCK_DAY                        0x406A // Mart egg hack: Fallarbor - RTC day count the current egg stock was rolled for
#define VAR_FALLARBOR_EGG_COMMON                           0x406B // Mart egg hack: Fallarbor - today's Common pick (0 Azumarill, 1 Octillery, 2 Vaporeon)
#define VAR_FALLARBOR_EGG_UNCOMMON                         0x406C // Mart egg hack: Fallarbor - today's Uncommon pick (0 Politoed, 1 Slowking, 2 Tentacruel)
#define VAR_FALLARBOR_EGG_RARE                             0x406D // Mart egg hack: Fallarbor - today's Rare pick (0 Starmie, 1 Crawdaunt, 2 Seismitoad)
#define VAR_FALLARBOR_EGG_SUPER                            0x406E // Mart egg hack: Fallarbor - 1 if the Haxorus egg is in stock today (1-in-20 roll), else 0
#define VAR_ROUTE116_STATE                               0x406F
#define VAR_LAVARIDGE_EGG_STOCK_DAY                        0x4070 // Mart egg hack: Lavaridge - RTC day count the current egg stock was rolled for
#define VAR_ROUTE118_STATE                               0x4071
#define VAR_ROUTE119_STATE                               0x4072
#define VAR_LAVARIDGE_EGG_COMMON                           0x4073 // Mart egg hack: Lavaridge - today's Common pick (0 Primeape, 1 Hitmonlee, 2 Hitmonchan)
#define VAR_ROUTE121_STATE                               0x4074
#define VAR_LAVARIDGE_EGG_UNCOMMON                         0x4075 // Mart egg hack: Lavaridge - today's Uncommon pick (0 Medicham, 1 Toxicroak, 2 Scrafty)
#define VAR_LAVARIDGE_EGG_RARE                             0x4076 // Mart egg hack: Lavaridge - today's Rare pick (0 Lucario, 1 Gallade, 2 Conkeldurr)
#define VAR_LAVARIDGE_EGG_SUPER                            0x4077 // Mart egg hack: Lavaridge - 1 if the Urshifu egg is in stock today (1-in-20 roll), else 0
#define VAR_FORTREE_EGG_STOCK_DAY                          0x4078 // Mart egg hack: Fortree - RTC day count the current egg stock was rolled for
#define VAR_FORTREE_EGG_COMMON                             0x4079 // Mart egg hack: Fortree - today's Common pick (0 Mightyena, 1 Sableye, 2 Banette)
#define VAR_FORTREE_EGG_UNCOMMON                           0x407A // Mart egg hack: Fortree - today's Uncommon pick (0 Gengar, 1 Scizor, 2 Houndoom)
#define VAR_ROUTE128_STATE                               0x407B
#define VAR_FORTREE_EGG_RARE                               0x407C // Mart egg hack: Fortree - today's Rare pick (0 Chandelure, 1 Aegislash, 2 Volcarona)
#define VAR_FORTREE_EGG_SUPER                              0x407D // Mart egg hack: Fortree - 1 if the Zoroark egg is in stock today (1-in-20 roll), else 0
#define VAR_MOSSDEEP_EGG_STOCK_DAY                         0x407E // Mart egg hack: Mossdeep - RTC day count the current egg stock was rolled for
#define VAR_MOSSDEEP_EGG_COMMON                            0x407F // Mart egg hack: Mossdeep - today's Common pick (0 Raichu, 1 Ampharos, 2 Leafeon)
#define VAR_MOSSDEEP_EGG_UNCOMMON                          0x4080 // Mart egg hack: Mossdeep - today's Uncommon pick (0 Manectric, 1 Roserade, 2 Luxray)
#define VAR_MOSSDEEP_EGG_RARE                              0x4081 // Mart egg hack: Mossdeep - today's Rare pick (0 Magnezone, 1 Electivire, 2 Torterra)
#define VAR_LITTLEROOT_HOUSES_STATE_MAY                  0x4082
#define VAR_PETALBURG_EGG_UNCOMMON                         0x4083 // Mart egg hack: Petalburg - today's Uncommon pick (0 Hariyama, 1 Cacturne, 2 Quagsire)
#define VAR_BIRCH_LAB_STATE                              0x4084
#define VAR_PETALBURG_GYM_STATE                          0x4085 // 0-1: Wally tutorial, 2-6: 0-4 badges, 7: Defeated Norman, 8: Rematch Norman
#define VAR_CONTEST_HALL_STATE                           0x4086
#define VAR_CABLE_CLUB_STATE                             0x4087
#define VAR_CONTEST_TYPE                                 0x4088
#define VAR_SECRET_BASE_INITIALIZED                      0x4089
#define VAR_CONTEST_PRIZE_PICKUP                         0x408A
#define VAR_PETALBURG_EGG_RARE                             0x408B // Mart egg hack: Petalburg - today's Rare pick (0 Tyranitar, 1 Metagross, 2 Dragonite)
#define VAR_LITTLEROOT_HOUSES_STATE_BRENDAN              0x408C
#define VAR_LITTLEROOT_RIVAL_STATE                       0x408D
#define VAR_BOARD_BRINEY_BOAT_STATE                      0x408E
#define VAR_DEVON_CORP_3F_STATE                          0x408F
#define VAR_BRINEY_HOUSE_STATE                           0x4090
#define VAR_PETALBURG_EGG_SUPER                            0x4091 // Mart egg hack: Petalburg - 1 if the Hydreigon egg is in stock today (1-in-20 roll), else 0
#define VAR_LITTLEROOT_INTRO_STATE                       0x4092
#define VAR_MAUVILLE_GYM_STATE                           0x4093
#define VAR_LILYCOVE_MUSEUM_2F_STATE                     0x4094
#define VAR_LILYCOVE_FAN_CLUB_STATE                      0x4095
#define VAR_BRINEY_LOCATION                              0x4096
#define VAR_INIT_SECRET_BASE                             0x4097
#define VAR_PETALBURG_WOODS_STATE                        0x4098
#define VAR_LILYCOVE_CONTEST_LOBBY_STATE                 0x4099
#define VAR_RUSTURF_TUNNEL_STATE                         0x409A
#define VAR_RUSTBORO_EGG_STOCK_DAY                         0x409B // Mart egg hack: Rustboro - RTC day count the current egg stock was rolled for
#define VAR_ELITE_4_STATE                                0x409C
#define VAR_RUSTBORO_EGG_COMMON                            0x409D // Mart egg hack: Rustboro - today's Common pick (0 Swellow, 1 Xatu, 2 Togekiss)
#define VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE      0x409E
#define VAR_MOSSDEEP_SPACE_CENTER_STATE                  0x409F
#define VAR_SLATEPORT_HARBOR_STATE                       0x40A0
#define VAR_RUSTBORO_EGG_UNCOMMON                          0x40A1 // Mart egg hack: Rustboro - today's Uncommon pick (0 Crobat, 1 Grumpig, 2 Clefable)
#define VAR_SEAFLOOR_CAVERN_STATE                        0x40A2
#define VAR_CABLE_CAR_STATION_STATE                      0x40A3
#define VAR_SAFARI_WARP_STATE                            0x40A4 // see include/constants/safaris.h
#define VAR_TRICK_HOUSE_BEING_WATCHED_STATE              0x40A5
#define VAR_TRICK_HOUSE_FOUND_TRICK_MASTER               0x40A6
#define VAR_TRICK_HOUSE_ENTRANCE_STATE                   0x40A7
#define VAR_RUSTBORO_EGG_RARE                              0x40A8 // Mart egg hack: Rustboro - today's Rare pick (0 Gliscor, 1 Hawlucha, 2 Sigilyph)
#define VAR_CYCLING_CHALLENGE_STATE                      0x40A9
#define VAR_SLATEPORT_MUSEUM_1F_STATE                    0x40AA
#define VAR_TRICK_HOUSE_PUZZLE_1_STATE                   0x40AB
#define VAR_TRICK_HOUSE_PUZZLE_2_STATE                   0x40AC
#define VAR_TRICK_HOUSE_PUZZLE_3_STATE                   0x40AD
#define VAR_TRICK_HOUSE_PUZZLE_4_STATE                   0x40AE
#define VAR_TRICK_HOUSE_PUZZLE_5_STATE                   0x40AF
#define VAR_TRICK_HOUSE_PUZZLE_6_STATE                   0x40B0
#define VAR_TRICK_HOUSE_PUZZLE_7_STATE                   0x40B1
#define VAR_TRICK_HOUSE_PUZZLE_8_STATE                   0x40B2
#define VAR_WEATHER_INSTITUTE_STATE                      0x40B3
#define VAR_SS_TIDAL_STATE                               0x40B4
#define VAR_TRICK_HOUSE_ENTER_FROM_CORRIDOR              0x40B5
#define VAR_TRICK_HOUSE_PUZZLE_7_STATE_2                 0x40B6 // Leftover from RS, never set
#define VAR_SLATEPORT_FAN_CLUB_STATE                     0x40B7
#define VAR_RUSTBORO_EGG_SUPER                             0x40B8 // Mart egg hack: Rustboro - 1 if the Dragapult egg is in stock today (1-in-20 roll), else 0
#define VAR_MT_PYRE_STATE                                0x40B9
#define VAR_NEW_MAUVILLE_STATE                           0x40BA
#define VAR_SLATEPORT_EGG_STOCK_DAY                        0x40BB // Mart egg hack: Slateport - RTC day count the current egg stock was rolled for
#define VAR_BRAVO_TRAINER_BATTLE_TOWER_ON                0x40BC
#define VAR_JAGGED_PASS_ASH_WEATHER                      0x40BD
#define VAR_GLASS_WORKSHOP_STATE                         0x40BE
#define VAR_METEOR_FALLS_STATE                           0x40BF
#define VAR_SOOTOPOLIS_MYSTERY_EVENTS_STATE              0x40C0
#define VAR_TRICK_HOUSE_PRIZE_PICKUP                     0x40C1
#define VAR_PACIFIDLOG_TM_RECEIVED_DAY                   0x40C2
#define VAR_VICTORY_ROAD_1F_STATE                        0x40C3
#define VAR_FOSSIL_RESURRECTION_STATE                    0x40C4
#define VAR_WHICH_FOSSIL_REVIVED                         0x40C5
#define VAR_STEVENS_HOUSE_STATE                          0x40C6
#define VAR_OLDALE_RIVAL_STATE                           0x40C7
#define VAR_JAGGED_PASS_STATE                            0x40C8
#define VAR_SCOTT_PETALBURG_ENCOUNTER                    0x40C9
#define VAR_SKY_PILLAR_STATE                             0x40CA
#define VAR_MIRAGE_TOWER_STATE                           0x40CB
#define VAR_FOSSIL_MANIAC_STATE                          0x40CC
#define VAR_CABLE_CLUB_TUTORIAL_STATE                    0x40CD
#define VAR_FRONTIER_BATTLE_MODE                         0x40CE
#define VAR_FRONTIER_FACILITY                            0x40CF
#define VAR_HAS_ENTERED_BATTLE_FRONTIER                  0x40D0 // Var is used like a flag.
#define VAR_SCOTT_STATE                                  0x40D1
#define VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE               0x40D2
#define VAR_DEX_UPGRADE_JOHTO_STARTER_STATE              0x40D3
#define VAR_SS_TIDAL_SCOTT_STATE                         0x40D4 // Always equal to FLAG_MET_SCOTT_ON_SS_TIDAL
#define VAR_ROAMER_POKEMON                               0x40D5 // 0 = Latias, 1 = Latios
#define VAR_TRAINER_HILL_IS_ACTIVE                       0x40D6
#define VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE                 0x40D7
#define VAR_SOOTOPOLIS_WALLACE_STATE                     0x40D8
#define VAR_HAS_TALKED_TO_SEAFLOOR_CAVERN_ENTRANCE_GRUNT 0x40D9
#define VAR_REGISTER_BIRCH_STATE                         0x40DA
#define VAR_PETALBURG_EGG_STOCK_DAY                        0x40DB // Mart egg hack: Petalburg - RTC day count the current egg stock was rolled for
#define VAR_PETALBURG_EGG_COMMON                           0x40DC // Mart egg hack: Petalburg - today's Common pick (0 Machamp, 1 Shiftry, 2 Whiscash)
#define VAR_GIFT_PICHU_SLOT                              0x40DD
#define VAR_GIFT_UNUSED_1                                0x40DE // Var is written to, but never read
#define VAR_STORM_RIDGE_BOSS_DAY                         0x40DE // Grind area hack: alias of VAR_GIFT_UNUSED_1 — RTC day count the Storm Ridge boss was last beaten
#define VAR_MOSSDEEP_EGG_SUPER                             0x40DF // Mart egg hack: Mossdeep - 1 if the Rotom egg is in stock today (1-in-20 roll), else 0
#define VAR_QUARRY_BOSS_DAY                              0x40E0 // Grind area hack: RTC day count the Sunbaked Quarry boss was last beaten (was VAR_GIFT_UNUSED_3)
#define VAR_SOOTOPOLIS_EGG_STOCK_DAY                       0x40E1 // Mart egg hack: Sootopolis - RTC day count the current egg stock was rolled for
#define VAR_SOOTOPOLIS_EGG_COMMON                          0x40E2 // Mart egg hack: Sootopolis - today's Common pick (0 Nidoking, 1 Nidoqueen, 2 Arcanine)
#define VAR_SOOTOPOLIS_EGG_UNCOMMON                        0x40E3 // Mart egg hack: Sootopolis - today's Uncommon pick (0 Staraptor, 1 Weavile, 2 Heracross)
#define VAR_SOOTOPOLIS_EGG_RARE                            0x40E4 // Mart egg hack: Sootopolis - today's Rare pick (0 Alakazam, 1 Excadrill, 2 Espeon)
#define VAR_DELIVERY_QUEST_STATE                           0x40E5 // Delivery quests hack: 0 Q1 not offered, 1 Q1 accepted, 2 Q1 done, 3 Q2 accepted, 4 Q2 done, 5 Q3 accepted, 6 all done
#define VAR_DAILY_SLOTS                                  0x40E6
#define VAR_DAILY_WILDS                                  0x40E7
#define VAR_DAILY_BLENDER                                0x40E8
#define VAR_DAILY_PLANTED_BERRIES                        0x40E9
#define VAR_DAILY_PICKED_BERRIES                         0x40EA
#define VAR_DAILY_ROULETTE                               0x40EB
#define VAR_SECRET_BASE_STEP_COUNTER                     0x40EC // Used by Secret Base TV programs
#define VAR_SECRET_BASE_LAST_ITEM_USED                   0x40ED // Used by Secret Base TV programs
#define VAR_SECRET_BASE_LOW_TV_FLAGS                     0x40EE // Used by Secret Base TV programs
#define VAR_SECRET_BASE_HIGH_TV_FLAGS                    0x40EF // Used by Secret Base TV programs
#define VAR_SECRET_BASE_IS_NOT_LOCAL                     0x40F0 // Set to TRUE while in another player's secret base.
#define VAR_DAILY_BP                                     0x40F1
#define VAR_WALLY_CALL_STEP_COUNTER                      0x40F2
#define VAR_SCOTT_FORTREE_CALL_STEP_COUNTER              0x40F3
#define VAR_ROXANNE_CALL_STEP_COUNTER                    0x40F4
#define VAR_SCOTT_BF_CALL_STEP_COUNTER                   0x40F5
#define VAR_RIVAL_RAYQUAZA_CALL_STEP_COUNTER             0x40F6
#define VAR_SLAYER_TASK                                  0x40F7 // Slayer hack: target species (SPECIES_NONE = no task)
#define VAR_SLAYER_TASK_COUNT                            0x40F8 // Slayer hack: defeats of the target species so far
#define VAR_SLAYER_TASK_COMPLETED                        0x40F9 // Slayer hack: total slayer tasks completed (drives tiers)
#define VAR_MART_EGG_STOCK_DAY                           0x40FA // Mart egg hack: RTC day count the current egg stock was rolled for
#define VAR_MART_EGG_COMMON                              0x40FB // Mart egg hack: today's Common pick (0 Ludicolo, 1 Gyarados, 2 Swampert)
#define VAR_MART_EGG_UNCOMMON                            0x40FC // Mart egg hack: today's Uncommon pick (0 Azumarill, 1 Breloom, 2 Gardevoir)
#define VAR_MART_EGG_RARE                                0x40FD // Mart egg hack: today's Rare pick (0 Aggron, 1 Flygon, 2 Salamence)
#define VAR_MART_EGG_GARCHOMP                            0x40FE // Mart egg hack: 1 if the Garchomp egg is in stock today (1-in-20 roll), else 0
#define VAR_FOUNTAIN_LAST_DAY                            0x40FF // Fountain hack: RTC day count the fountain was last used
#define VAR_CANOPY_MIRE_BOSS_DAY                         0x4100 // Grind area hack: RTC day count the Canopy Mire boss was last beaten
#define VAR_TIDAL_COVES_BOSS_DAY                         0x4101 // Grind area hack: RTC day count the Tidal Coves boss was last beaten
#define VAR_SOOTOPOLIS_EGG_SUPER                         0x4102 // Mart egg hack: Sootopolis - 1 if the Greninja egg is in stock today (1-in-20 roll), else 0
#define VAR_MIRE_GRUNT_STATE                             0x4103 // Grind area hack: Canopy Mire grunt cutscene state (0 = not done, 1 = done)
#define VAR_QUARRY_GRUNT_STATE                           0x4104 // Grind area hack: Sunbaked Quarry grunt cutscene state (0 = not done, 1 = done)
#define VAR_COVES_GRUNT_STATE                            0x4105 // Grind area hack: Tidal Coves grunt cutscene state (0 = not done, 1 = done)
#define VAR_RIDGE_GRUNT_STATE                            0x4106 // Grind area hack: Storm Ridge grunt cutscene state (0 = not done, 1 = done)
#define VAR_MIRE_FLOOR                                   0x4107 // Mire dungeon hack: current dungeon floor (1-25, 0 = not in dungeon)
#define VAR_MIRE_FLOOR_COUNT                             0x4108 // Mire dungeon hack: trainers beaten on the current floor (0-9)
#define VAR_MIRE_FLOOR_BOSS                              0x4109 // Mire dungeon hack: 1 if the floor boss (Breloom) is beaten
#define VAR_QUARRY_FLOOR                                 0x410A // Quarry dungeon hack: current dungeon floor (1-25, 0 = not in dungeon)
#define VAR_QUARRY_FLOOR_COUNT                           0x410B // Quarry dungeon hack: trainers beaten on the current floor (0-9)
#define VAR_QUARRY_FLOOR_BOSS                            0x410C // Quarry dungeon hack: 1 if the floor boss (Tyranitar) is beaten
#define VAR_COVES_FLOOR                                   0x410D // Coves dungeon hack: current dungeon floor (1-25, 0 = not in dungeon)
#define VAR_COVES_FLOOR_COUNT                             0x410E // Coves dungeon hack: trainers beaten on the current floor (0-9)
#define VAR_COVES_FLOOR_BOSS                              0x410F // Coves dungeon hack: 1 if the floor boss (Gyarados) is beaten
#define VAR_RIDGE_FLOOR                                   0x4110 // Ridge dungeon hack: current dungeon floor (1-25, 0 = not in dungeon)
#define VAR_RIDGE_FLOOR_COUNT                             0x4111 // Ridge dungeon hack: trainers beaten on the current floor (0-9)
#define VAR_RIDGE_FLOOR_BOSS                              0x4112 // Ridge dungeon hack: 1 if the floor boss (Electivire) is beaten
#define VAR_MIRE_HATCH_QUEST                             0x4113 // Unique quest: Mire herbalist's Lotad egg (0 not offered, 1 active, 2 done)
#define VAR_QUARRY_DELIVERY_QUEST                        0x4114 // Unique quest: Quarry potter's Lavaridge delivery (0 not offered, 1 active, 2 done)
#define VAR_COVES_FEEBAS_QUEST                           0x4115 // Unique quest: Coves fisher's Feebas egg (0 not offered, 1 active, 2 done)
#define VAR_RIDGE_REMATCH_QUEST                          0x4116 // Unique quest: Ridge kid's 2-mon Electivire rematch (0 not offered, 1 active, 2 done)
#define VAR_NOTES_QUEST                              0x4117 // Littleroot quest: Birch's lost field notes (0 not offered, 1 active, 2 notes found, 3 done)
#define VAR_AIDE_TEST_QUEST                          0x4118 // Littleroot quest: the lab aide's practice battle (0 not offered, 1 active, 2 done)
#define VAR_VANISHED_EGG_QUEST                             0x4119 // Oldale quest: old woman's vanished egg (0 not offered, 1 active, 2 clue found, 3 witnesses asked, 4 done)
#define VAR_EGG_MERCHANT_QUEST                             0x411A // Oldale quest: egg merchant (0 not offered, 1 met, 2 done)
#define VAR_RUSTBORO_TUNNEL_QUEST                          0x411B // Rustboro quest 1: clear the tunnel (0 not offered, 1 active, 2 one cleared, 3 two cleared, 4 all cleared, 5 done)
#define VAR_RUSTBORO_MACHINE_QUEST                         0x411C // Rustboro quest 2: Devon's broken machine (0 not offered, 1 active, 2 gear found, 3 done)
#define VAR_RUSTBORO_NIGHT_SHIFT_QUEST                     0x411D // Rustboro quest 3: the night shift (0 not offered, 1 active, 2 egg crate found, 3 done)
#define VAR_RUSTBORO_FOSSIL_QUEST                          0x411E // Rustboro quest 4: the fossil thief (0 not offered, 1 active, 2 fossil recovered, 3 done)
#define VAR_MAY_BREAKIN_STATE                              0x411F // May break-in scene (0 not started, 1 summoned - scene armed, 2 done)
#define VAR_DEWFORD_GAUNTLET_QUEST                         0x4120 // Dewford quest 1: the Granite Gauntlet (0 not offered, 1 active, 2 one won, 3 two won, 4 ready to hand in, 5 done)
#define VAR_DEWFORD_RIDDLE_QUEST                           0x4121 // Dewford quest 2: the Cave Echo (0 not offered, 1 active, 2 done)
#define VAR_DEWFORD_LEDGER_QUEST                           0x4122 // Dewford quest 3: the Ferry Ledger (0 not offered/locked, 1 active, 2 sailor lead, 3 dockworker lead, 4 night boat found, 5 done)
#define VAR_DEWFORD_LOAD_QUEST                             0x4123 // Dewford quest 4: the Heavy Load (0 not offered/locked, 1 active, 2 done)
#define VAR_SLATEPORT_HAGGLE_QUEST                         0x4124 // Slateport quest 1: the Market Haggle (0 not offered, 1 round 1 done, 2 one witness, 3 two witnesses, 4 three witnesses, 5 confronted, 6 nephew beaten, 7 done)
#define VAR_SLATEPORT_WATCH_QUEST                          0x4125 // Slateport quest 2: the Museum Night Watch (0 not offered, 1 stakeout done, 2 sailor lead, 3 feather identified, 4 reported, 5 done)
#define VAR_MAUVILLE_WAGER_QUEST                           0x4126 // Mauville quest 1: the Game Corner Bet (0 not offered, 1 bet placed, 2 won clean, 3 lost bet, 4 Rollo beaten, 5 reported, 6 done)
#define VAR_MAUVILLE_RACE_QUEST                            0x4127 // Mauville quest 2: the Bike Shop Rush (0 not offered, 1 race 1 done, 2 race 2 done, 3 Axel beaten, 4 Dash beaten, 5 reported, 6 ready to hand in, 7 prize taken, 8 done)
#define VAR_MAUVILLE_MACHINE_QUEST                         0x4128 // Mauville quest 3: the New Machine (0 not offered/locked, 1 eavesdropped, 2 reported, 3 watched them leave, 4 docket read, 5 hand-in ready, 6 done)
#define VAR_MAUVILLE_POWER_QUEST                           0x4129 // Mauville quest 4: the Power Drain (0 not offered/locked, 1 surveying, 2 one substation, 3 two substations, 4 three substations, 5 four substations, 6 listened at door, 7 reported, 8 done)
#define VAR_LAVARIDGE_NURSE_QUEST                          0x412A // Lavaridge quest 1: the Hot Spring Nurse (0 not offered, 1 active, 2 Slugma healed, 3 Torkoal beaten, 4 done, 5 done + gossip told)
#define VAR_LAVARIDGE_TRAIL_QUEST                          0x412B // Lavaridge quest 2: the Volcano Trail (0 not offered, 1 active, 2 first prints, 3 second prints, 4 third prints, 5 dropped bottle, 6 hiker found, 7 pack recovered, 8 done)
#define VAR_LAVARIDGE_COAL_QUEST                           0x412C // Lavaridge quest 3: the Coal Buyer (0 not offered/locked, 1 holding coal, 2 holding flint, 3 holding charm, 4 paid, 5 done)
#define VAR_LAVARIDGE_FURNACE_QUEST                        0x412D // Lavaridge quest 4: the Old Furnace (0 not offered/locked, 1 active, 2 crate seen, 3 reported, 4 Houndoom beaten, 5 done)
#define VAR_PETALBURG_ESCORT_QUEST                         0x412E // Petalburg quest 1: the Gym Kid (0 not offered, 1 active, 2 Timmy beaten, 3 done)
#define VAR_PETALBURG_FISHING_QUEST                        0x412F // Petalburg quest 2: the Fisherman's Catch (0 not offered, 1 active, 2 Goldeen caught, 3 Gus beaten, 4 done)
#define VAR_PETALBURG_SCHOOL_QUEST                         0x4130 // Petalburg quest 3: the School Visit (0 not offered/locked, 1 active, 2 showcased, 3 demo won, 4 done)
#define VAR_PETALBURG_WOODS_QUEST                          0x4131 // Petalburg quest 4: the Woods Path (0 not offered/locked, 1 active, 2 lured, 3 thief beaten, 4 done)
#define VAR_VERDANTURF_WINDMILL_QUEST                      0x4132 // Verdanturf quest 1: the Windmill Dispute (0 not offered, 1 active, 2 both sides heard, 3 Rusty beaten, 4 lever recovered, 5 verdict given, 6 done, 7 done one-sided, 8 done one-sided)
#define VAR_VERDANTURF_JUDGE_QUEST                         0x4133 // Verdanturf quest 2: the Contest Judge (0 not offered, 1 active, 2 met all three, 3 round 1 done, 4 round 2 done, 5 round 3 done, 6 presentations done, 7 winner picked, 8 done right pick, 9 done wrong pick)
#define VAR_FALLARBOR_METEOR_QUEST                         0x4134 // Fallarbor quest 2: the Meteor Count (0 not offered, 1 active, 2 counted, 3 mismatch found, 4 done)
#define VAR_FALLARBOR_METEOR_COUNT                         0x4135 // Fallarbor meteor bits counted (0-5)
#define VAR_FALLARBOR_DIG_QUEST                            0x4136 // Fallarbor quest 1: the Ash Dig (0 not offered, 1 active, 2 first fossil dug, 3 deep spot found, 4 Numel beaten, 5 done)
#define VAR_FORTREE_GARDEN_QUEST                           0x4137 // Fortree quest 1: the Rooftop Garden (0 not offered, 1 planted, 2 has can, 3 watered, 4 pest out, 5 pest beaten, 6 done)
#define VAR_FORTREE_HIDEOUT_QUEST                          0x4138 // Fortree quest 2: the Treehouse Hideout (0 not offered, 1 active, 2 found 1, 3 found 2, 4 done)
#define VAR_FORTREE_LEDGER_QUEST                           0x4139 // Fortree quest 3: the Treehouse Ledger (0 not offered/locked, 1 active, 2 all three asked, 3 Pip confronted, 4 rope found, 5 done)
#define VAR_FORTREE_THIEF_QUEST                            0x413A // Fortree quest 4: the Nest Thief (0 not offered/locked, 1 fake egg planted, 2 thief beaten, 3 done)
#define VAR_FORTREE_GARDEN_DAY                             0x413B // Fortree garden: RTC day count the berry was planted (GetLocalDayCount)
#define VAR_LILYCOVE_AUCTION_QUEST                         0x413C // Lilycove quest 1: the Art Auction (0 not offered, 1 accepted, 2 painting verified, 3 bid won, 4 Sterling beaten, 5 done)
#define VAR_LILYCOVE_DONATION_QUEST                        0x413D // Lilycove quest 2: the Museum Donation (0 not offered, 1 active, 2 done)
#define VAR_MOSSDEEP_TOUR_QUEST                            0x413E // Mossdeep quest 1: the Space Centre Tour (0 not offered, 1 active, 2 one stop, 3 two stops, 4 three stops, 5 four stops, 6 guide beaten, 7 done)
#define VAR_MOSSDEEP_MIND_QUEST                            0x413F // Mossdeep quest 2: the Mind Reader (0 not offered, 1 active, 2 first round done, 3 done)
#define VAR_MOSSDEEP_ROCK_QUEST                            0x4140 // Mossdeep quest 3: the White Rock (0 not offered/locked, 1 active, 2 tribute given, 3 carving seen, 4 done)
#define VAR_MOSSDEEP_FLOOR_QUEST                           0x4141 // Mossdeep quest 4: the Restricted Floor (0 not offered/locked, 1 active, 2 manifest read, 3 agent beaten, 4 reported, 5 done)
#define VAR_SOOTOPOLIS_DIVE_QUEST                          0x4142 // Sootopolis quest 1: the Dive (0 not offered, 1 searching, 2 one spot, 3 two spots, 4 ring found, 5 done)
#define VAR_SOOTOPOLIS_BAKE_QUEST                          0x4143 // Sootopolis quest 2: the Bake-Off (0 not offered, 1 gathering, 2 dish cooked, 3 Bruno beaten, 4 done)
#define VAR_SOOTOPOLIS_SPONSOR_QUEST                       0x4144 // Sootopolis quest 3: the Young Diver (0 not offered/locked, 1 active, 2 egg given, 3 hatched, 4 done)
#define VAR_SOOTOPOLIS_SPONSOR_SPECIES                     0x4145 // Sootopolis sponsor: species of the egg given to the young diver
#define VAR_SOOTOPOLIS_WATCHER_QUEST                       0x4146 // Sootopolis quest 4: the Cave Watcher (0 not offered/locked, 1 active, 2 cave asked, 3 pocket asked, 4 cracked, 5 grunt beaten, 6 done)
#define VAR_PACIFIDLOG_BOTTLE_QUEST                        0x4147 // Pacifidlog quest 1: the Drifting Bottle (0 not offered, 1 reply written, 2 done)
#define VAR_PACIFIDLOG_WAILMER_QUEST                       0x4148 // Pacifidlog quest 2: the Beached Wailmer (0 not offered, 1 active, 2 coaxed, 3 done)
#define VAR_EVERGRANDE_TRIAL_QUEST                         0x4149 // Ever Grande quest 1: the Veteran's Trial (0 not offered/locked, 1 active, 2 done)
#define VAR_EVERGRANDE_GUESTBOOK_QUEST                     0x414A // Ever Grande quest 2: the Guest Book (0 not offered/locked, 1 active, 2 done)
#define VAR_EVERGRANDE_ADVICE                              0x414B // Ever Grande guest book: advice line picked (0 none, 1 Trust your team, 2 Lose and come back, 3 Enjoy the walk up)
#define VAR_SCRAPWORKS_COAT_QUEST                          0x414C // Scrapworks quest 1: The Foreman's Coat (0 not offered, 1 active, 2 done)
#define VAR_SCRAPWORKS_MANIFEST_QUEST                      0x414D // Scrapworks quest 2: The Manifest (0 not offered/locked, 1 active, 2 manifest read, 3 sealed crate found, 4 done)

#define VARS_END                                         0x414D
#define VARS_COUNT                                       (VARS_END - VARS_START + 1)

// FRLG vars
#define VAR_MASSAGE_COOLDOWN_STEP_COUNTER   0
#define VAR_ELEVATOR_FLOOR                  0
#define VAR_RESORT_GORGEOUS_REQUESTED_MON   0
#define VAR_RESORT_GORGEOUS_REWARD          0
#define VAR_RESORT_GOREGEOUS_STEP_COUNTER   0
#define VAR_TRAINER_CARD_MON_ICON_TINT_IDX  0
#define VAR_TRAINER_CARD_MON_ICON_1         0
#define VAR_TRAINER_CARD_MON_ICON_2         0
#define VAR_TRAINER_CARD_MON_ICON_3         0
#define VAR_TRAINER_CARD_MON_ICON_4         0
#define VAR_TRAINER_CARD_MON_ICON_5         0
#define VAR_TRAINER_CARD_MON_ICON_6         0
#define VAR_HERACROSS_SIZE_RECORD           0
#define VAR_MAGIKARP_SIZE_RECORD            0
#define VAR_HOF_BRAG_STATE                  0
#define VAR_EGG_BRAG_STATE                  0
#define VAR_LINK_WIN_BRAG_STATE             0
#define VAR_RENEWABLE_ITEM_STEP_COUNTER     0

#define VAR_MAP_SCENE_PALLET_TOWN_OAK                        0
#define VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB         0
#define VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE               0
#define VAR_MAP_SCENE_VIRIDIAN_CITY_MART                     0
#define VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN                  0
#define VAR_MAP_SCENE_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB  0
#define VAR_MAP_SCENE_ROUTE16                                0
#define VAR_MAP_SCENE_ROUTE22                                0
#define VAR_MAP_SCENE_INDIGO_PLATEAU_EXTERIOR                0
#define VAR_MAP_SCENE_POKEMON_LEAGUE                         0
#define VAR_MAP_SCENE_TRAINER_TOWER                          0
#define VAR_MAP_SCENE_POKEMON_CENTER_TEALA                   0

#endif

#define SPECIAL_VARS_START            0x8000
// special vars
// They are commonly used as parameters to commands, or return values from commands.
#define VAR_0x8000                    0x8000
#define VAR_0x8001                    0x8001
#define VAR_0x8002                    0x8002
#define VAR_0x8003                    0x8003
#define VAR_0x8004                    0x8004
#define VAR_0x8005                    0x8005
#define VAR_0x8006                    0x8006
#define VAR_0x8007                    0x8007
#define VAR_0x8008                    0x8008
#define VAR_0x8009                    0x8009
#define VAR_0x800A                    0x800A
#define VAR_0x800B                    0x800B
#define VAR_FACING                    0x800C
#define VAR_RESULT                    0x800D
#define VAR_ITEM_ID                   0x800E
#define VAR_LAST_TALKED               0x800F
#define VAR_CONTEST_RANK              0x8010
#define VAR_CONTEST_CATEGORY          0x8011
#define VAR_MON_BOX_ID                0x8012
#define VAR_MON_BOX_POS               0x8013
#define VAR_UNUSED_0x8014             0x8014
#define VAR_TRAINER_BATTLE_OPPONENT_A 0x8015 // Alias of TRAINER_BATTLE_PARAM.opponentA

#define SPECIAL_VARS_END              0x8015

// FRLG special vars (currently zeroed out)
#define VAR_TEXT_COLOR                0
#define VAR_PREV_TEXT_COLOR           0

// Text color ids for VAR_TEXT_COLOR / VAR_PREV_TEXT_COLOR
#define NPC_TEXT_COLOR_MALE      0 // Blue, for male NPCs
#define NPC_TEXT_COLOR_FEMALE    1 // Red, for female NPCs
#define NPC_TEXT_COLOR_MON       2 // Black, for Pokémon
#define NPC_TEXT_COLOR_NEUTRAL   3 // Black, for inanimate objects and messages from the game
#define NPC_TEXT_COLOR_DEFAULT 255 // If an NPC is selected, use the color specified by GetColorFromTextColorTable, otherwise use Neutral.

// If an overworld trigger uses this pseudo-variable as the trigger check,
// then the script will be run using RunScriptImmediately instead of in the
// global script context. This means it will run faster, but cannot do any
// cutscenes nor call a wait command. Used for weather effects in vanilla.
#define TRIGGER_RUN_IMMEDIATELY   0

// Temp var aliases
#define VAR_TEMP_CHALLENGE_STATUS  VAR_TEMP_0

#define VAR_TEMP_MIXED_RECORDS         VAR_TEMP_0
#define VAR_TEMP_RECORD_MIX_GIFT_ITEM  VAR_TEMP_1

#define VAR_TEMP_PLAYING_PYRAMID_MUSIC  VAR_TEMP_E

#define VAR_TEMP_FRONTIER_TUTOR_SELECTION  VAR_TEMP_D
#define VAR_TEMP_FRONTIER_TUTOR_ID         VAR_TEMP_E

#define VAR_TEMP_TRANSFERRED_SPECIES  VAR_TEMP_1

#if TESTING
#define TESTING_VARS_START                  0x9000
#define TESTING_VAR_DIFFICULTY              (TESTING_VARS_START + 0x0)
#define TESTING_VAR_TRAINER_SLIDES          (TESTING_VARS_START + 0x1)
#define TESTING_VAR_UNUSED_2                (TESTING_VARS_START + 0x2)
#define TESTING_VAR_UNUSED_3                (TESTING_VARS_START + 0x3)
#define TESTING_VAR_UNUSED_4                (TESTING_VARS_START + 0x4)
#define TESTING_VAR_UNUSED_5                (TESTING_VARS_START + 0x5)
#define TESTING_VAR_UNUSED_6                (TESTING_VARS_START + 0x6)
#define TESTING_VAR_UNUSED_7                (TESTING_VARS_START + 0x7)
#endif // TESTING

#endif // GUARD_CONSTANTS_VARS_H
