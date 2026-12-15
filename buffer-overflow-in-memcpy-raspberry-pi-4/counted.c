// SPDX-License-Identifier: GPL-2.0-only
/*
 * counted.c - what size does the compiler report for a flexible array
 * annotated with counted_by, before and after the counter is set?
 *
 * Companion to the TECH VEDA Debug Story
 * "Linux memcpy Buffer Overflow on Raspberry Pi 4: Root Cause and Fix".
 */
#include <stdio.h>
#include <stdlib.h>

struct item {
	unsigned int datalen;
	unsigned char data[] __attribute__((counted_by(datalen)));
};

int main(void)
{
	struct item *it = calloc(1, sizeof(*it) + 32);

	if (!it)
		return 1;

	printf("before: %zu\n", __builtin_dynamic_object_size(it->data, 1));
	it->datalen = 32;
	printf("after:  %zu\n", __builtin_dynamic_object_size(it->data, 1));

	free(it);
	return 0;
}
