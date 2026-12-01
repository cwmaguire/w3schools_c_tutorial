# Built by Grok
# (I'm learning C, I don't want to learn Make again)

CFLAGS := -Wall -Wextra -Wpedantic

sources := $(filter-out 28_a.c,$(wildcard *.c))
programs := $(patsubst %.c,%,$(sources))

# GTK 4. pkg-config --cflags go in the compile step; --libs must follow the objects.
gtk4_cflags := $(shell pkg-config --cflags gtk4)
gtk4_libs := $(shell pkg-config --libs gtk4)

all: $(programs)

# target-dependent variables: set these when 33_gtk is being resolved
33_gtk: CPPFLAGS += $(gtk4_cflags)
33_gtk: LDLIBS += $(gtk4_libs)

28_b: 28_b.o 28_a.o
	$(CC) $(CFLAGS) $^ -o $@

28_a.o: 28_a.c 28_a.h
28_b.o: 28_b.c 28_a.h
