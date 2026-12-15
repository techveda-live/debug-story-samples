# SPDX-License-Identifier: GPL-2.0-only
CC ?= clang
CFLAGS ?= -O2 -Wall

all: counted

counted: counted.c
	$(CC) $(CFLAGS) -o $@ $<

run: counted
	./counted

clean:
	rm -f counted

.PHONY: all run clean
