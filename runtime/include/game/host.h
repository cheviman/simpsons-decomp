/**
 *    Name:        host.h
 *    Description: what the game asks of the computer it is built for: the order of its bytes, and an alignment
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_HOST_H
#define GAME_HOST_H

/* The order of the computer's bytes: the compiler says it where it can (MSVC's computers are all little endian), and
   -DGAME_BIG_ENDIAN=0 or 1 gives it */
#ifndef GAME_BIG_ENDIAN
#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__)
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define GAME_BIG_ENDIAN 1
#else
#define GAME_BIG_ENDIAN 0
#endif
#else
#define GAME_BIG_ENDIAN 0
#endif
#endif

#ifdef __cplusplus
#define GAME_ALIGN4 alignas(4)
#else
#define GAME_ALIGN4 _Alignas(4)
#endif

#endif
