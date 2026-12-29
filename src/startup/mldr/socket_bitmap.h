/*
This file is part of Darling.

Copyright (C) 2017 Lubos Dolezel

Darling is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Darling is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Darling.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _MLDR_SOCKET_BITMAP_H_
#define _MLDR_SOCKET_BITMAP_H_

#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include "elfcalls/elfcalls.h"

// Hands out file descriptor numbers counting down from the top of RLIMIT_NOFILE,
// down to DARLING_INTERNAL_FD_BASE, so that mldr's own sockets and pipes stay out of
// the way of the program's descriptors (which are the numbers below that base).

// The numbers count down from at most this (see socket_bitmap_get). mldr raises the
// Linux soft limit of a process to it where the hard limit allows, so that the
// sockets of the process's threads have room above the program's own descriptors.
#define SOCKET_BITMAP_MAX_LIMIT 16384

typedef struct socket_bitmap {
	pthread_mutex_t mutex;
	/**
	 * This is always next lowest available index.
	 * If this is equal to #bit_length, then the bitmap is full.
	 */
	size_t next_index;
	uint8_t* bits;
	size_t bit_length;
	int highest;
	// The lowest descriptor number the bitmap hands out; zero in a bitmap whose
	// range was chosen by its caller (the host tests). socket_bitmap_get sets it to
	// DARLING_INTERNAL_FD_BASE when it derives the range from RLIMIT_NOFILE, so
	// mldr's descriptors never take a number a program can own.
	int lowest;
} socket_bitmap_t;

int socket_bitmap_get(socket_bitmap_t* bitmap);
void socket_bitmap_put(socket_bitmap_t* bitmap, int socket);

// Duplicates `fd` onto a descriptor number from the bitmap and returns it. `fd` itself
// is left open. A number that is already in use, for example by
// a native library, is never replaced. If `fd` already is on the slot, `fd` itself is
// returned, so callers close the original only when the result differs from it.
// When the bitmap has no number left, the result is one above its range (still in
// Darling's internal range), or `fd` itself when `fd` already is an internal
// descriptor, or -1 when no internal number can be had.
int socket_bitmap_place(socket_bitmap_t* bitmap, int fd);

// Called around fork() so that the child gets a consistent copy of the bitmap
// and an unlocked mutex.
void socket_bitmap_fork_prepare(socket_bitmap_t* bitmap);
void socket_bitmap_fork_parent(socket_bitmap_t* bitmap);
void socket_bitmap_fork_child(socket_bitmap_t* bitmap);

#endif // _MLDR_SOCKET_BITMAP_H_
