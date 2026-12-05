CC ?= cc
AR ?= ar
CPPFLAGS += -Iinclude
CFLAGS ?= -O2
WARNINGS ?= -Wall -Wextra -Wpedantic
CSTD = -std=c99
LDLIBS += -lm
BUILD ?= build/release
SOURCES := src/core/gb_graph.c src/io/gb_io.c src/flip/gb_flip.c src/algorithms/gb_sort.c src/basic/gb_basic.c src/generators/gb_rand.c src/dijk/gb_dijk.c src/io/gb_save.c
OBJECTS := $(SOURCES:%.c=$(BUILD)/%.o)
LIB := $(BUILD)/libgraphbase.a
TEST := $(BUILD)/test_graphbase
REGRESSION := $(BUILD)/test_core_regression
EXAMPLE := $(BUILD)/gb_example
.PHONY: all test regression run-example clean debug release sanitize
all: $(LIB) $(TEST) $(REGRESSION)
$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CSTD) $(WARNINGS) $(CFLAGS) -MMD -MP -c $< -o $@
$(LIB): $(OBJECTS)
	$(AR) rcs $@ $^
$(TEST): $(BUILD)/src/core/test_graphbase.o $(LIB)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)
$(REGRESSION): $(BUILD)/tests/regression/test_core.o $(LIB)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)
$(EXAMPLE): $(BUILD)/src/application/example.o $(LIB)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)
test: $(TEST) $(REGRESSION)
	$(REGRESSION)
	$(TEST)
regression: $(REGRESSION)
	$(REGRESSION)
run-example: $(EXAMPLE)
	$(EXAMPLE)
debug:
	$(MAKE) BUILD=build/debug CFLAGS="-O0 -g" all
release:
	$(MAKE) BUILD=build/release CFLAGS="-O2" all
sanitize:
	$(MAKE) BUILD=build/sanitize CFLAGS="-O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer" LDFLAGS="-fsanitize=address,undefined" test
clean:
	rm -rf build
-include $(OBJECTS:.o=.d) $(BUILD)/src/core/test_graphbase.d $(BUILD)/tests/regression/test_core.d $(BUILD)/src/application/example.d
