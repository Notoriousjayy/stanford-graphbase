# ──────────────────────────────────────────────────────────────────────
#  Stanford GraphBase — C Implementation
#  Makefile (per-module build)
# ──────────────────────────────────────────────────────────────────────

CC       = gcc
CFLAGS   = -O2 -Wall -std=c99
LDFLAGS  = -lm
AR       = ar
ARFLAGS  = rcs

# ── Source modules ───────────────────────────────────────────────────
MODULES  = gb_graph gb_io gb_flip gb_sort gb_basic gb_rand gb_dijk gb_save
OBJS     = $(MODULES:=.o)
HEADERS  = $(MODULES:=.h)

LIB      = libgraphbase.a
TEST_BIN = test_graphbase
EXAMPLE  = gb_example

# ── Default ──────────────────────────────────────────────────────────
all: $(LIB) $(TEST_BIN)

# ── Static library ───────────────────────────────────────────────────
$(LIB): $(OBJS)
	$(AR) $(ARFLAGS) $@ $^

# ── Compilation rules ────────────────────────────────────────────────
gb_graph.o: gb_graph.c gb_graph.h
	$(CC) $(CFLAGS) -c $< -o $@

gb_io.o: gb_io.c gb_io.h
	$(CC) $(CFLAGS) -c $< -o $@

gb_flip.o: gb_flip.c gb_flip.h
	$(CC) $(CFLAGS) -c $< -o $@

gb_sort.o: gb_sort.c gb_sort.h gb_flip.h
	$(CC) $(CFLAGS) -c $< -o $@

gb_basic.o: gb_basic.c gb_basic.h gb_graph.h
	$(CC) $(CFLAGS) -c $< -o $@

gb_rand.o: gb_rand.c gb_rand.h gb_graph.h gb_flip.h
	$(CC) $(CFLAGS) -c $< -o $@

gb_dijk.o: gb_dijk.c gb_dijk.h gb_graph.h
	$(CC) $(CFLAGS) -c $< -o $@

gb_save.o: gb_save.c gb_save.h gb_graph.h gb_io.h
	$(CC) $(CFLAGS) -c $< -o $@

# ── Test suite ───────────────────────────────────────────────────────
$(TEST_BIN): test_graphbase.c $(LIB) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ test_graphbase.c $(LIB) $(LDFLAGS)

test: $(TEST_BIN)
	./$(TEST_BIN)

# ── Example program ─────────────────────────────────────────────────
$(EXAMPLE): example.c $(LIB) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ example.c $(LIB) $(LDFLAGS)

run-example: $(EXAMPLE)
	./$(EXAMPLE)

# ── Housekeeping ─────────────────────────────────────────────────────
clean:
	rm -f $(OBJS) $(LIB) $(TEST_BIN) $(EXAMPLE)

.PHONY: all test run-example clean
