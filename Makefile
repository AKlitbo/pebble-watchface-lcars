# host specs for the face's own plain C, run from this folder in WSL or any Linux with a C compiler
# `make spec` builds each spec as its own Unity program and runs it, and stops at the first one that fails

# paf leaves the framework's tests out of paf/, so Unity comes from a framework checkout
# the default is the framework repo cloned beside this one. pass UNITY=<framework>/tests/c/spec/unity for another
UNITY ?= ../pebble-app-framework/tests/c/spec/unity
CFLAGS = -std=c11 -Wall -Wextra -Werror
BUILD = targets/spec

# each spec's include folders and sources
plugin_ids = -Isrc/c src/c/ops/plugin_ids.spec.c
plugin_slots = -Isrc/c -Ipaf/c/core src/c/ops/plugin_slots.spec.c src/c/ops/plugin_slots.c paf/c/core/wire/readings_panels.c
block_dim = -Isrc/c src/c/frame/block_dim.spec.c src/c/frame/block_dim.c
plugin_word = -Isrc/c -Ipaf/c/core src/c/ops/plugin_word.spec.c src/c/ops/plugin_word.c

SPECS = plugin_ids plugin_slots block_dim plugin_word

.PHONY: spec unity $(SPECS)
.DEFAULT_GOAL := spec

spec: $(SPECS)

unity:
	@test -f $(UNITY)/unity.c || { echo "no Unity at $(UNITY). Pass UNITY=<framework>/tests/c/spec/unity"; exit 1; }
	@mkdir -p $(BUILD)

$(SPECS): unity
	$(CC) $(CFLAGS) -I$(UNITY) $($@) $(UNITY)/unity.c -o $(BUILD)/$@
	./$(BUILD)/$@
