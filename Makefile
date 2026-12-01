# Built by Grok
# (I'm learning C, I don't want to learn Make again)

CFLAGS := -Wall -Wextra -Wpedantic

sources := $(filter-out 28_a.c,$(wildcard *.c))
programs := $(patsubst %.c,%,$(sources))

# GTK 4. pkg-config --cflags go in the compile step; --libs must follow the objects.
gtk4_cflags := $(shell pkg-config --cflags gtk4)
gtk4_libs := $(shell pkg-config --libs gtk4)

gtk_ := $(patsubst %.c,%,$(wildcard *gtk*.c))

all: $(programs)

# target-dependent variables: set these when 33_gtk is being resolved
$(gtk_): CPPFLAGS += $(gtk4_cflags)
$(gtk_): LDLIBS += $(gtk4_libs)

# all_c := $(wildcard *.c)
# words := a bc de apple

#34_gtk_hello_world:
#	@echo foo
#34_gtk_hello_world:
#	@echo $(all_c)
#	@echo $(gtk_)
#	@echo $(filter a%, $(words))
#	@echo foo

28_b: 28_b.o 28_a.o
	$(CC) $(CFLAGS) $^ -o $@

28_a.o: 28_a.c 28_a.h
28_b.o: 28_b.c 28_a.h
