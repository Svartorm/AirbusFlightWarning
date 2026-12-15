CC = gcc
GCOV = gcov
GCOVR = gcovr

CFLAGS += -std=gnu11 -Wall -Wextra
CRITERION_CFLAGS = $(shell pkg-config --cflags criterion)
CRITERION_LIBS = $(shell pkg-config --libs criterion)

BUILD_DIR := build
APP_BIN := $(BUILD_DIR)/flight-warning
APP_SOURCES := main.c $(wildcard src/*.c)
APP_OBJECTS := $(APP_SOURCES:%.c=$(BUILD_DIR)/app/%.o)

COVERAGE_BIN := $(BUILD_DIR)/coverage/flight-warning
COVERAGE_OBJECTS := $(APP_SOURCES:%.c=$(BUILD_DIR)/coverage/%.o)

TEST_BIN := $(BUILD_DIR)/test_suite
TEST_SOURCES := $(wildcard tests/test_*.c)

# Application modules used by unit tests, excluding main.o
TEST_MODULE_OBJECTS := $(filter-out $(BUILD_DIR)/coverage/main.o,$(COVERAGE_OBJECTS))

TEST_RUN_DIR := $(BUILD_DIR)/test-run
HTML_REPORT_DIR := $(BUILD_DIR)/coverage-html

.PHONY: all test coverage coverage-html clean

all: $(APP_BIN)

test: $(TEST_BIN) $(COVERAGE_BIN)
	$(RM) $(COVERAGE_OBJECTS:.o=.gcda)
	mkdir -p $(TEST_RUN_DIR)/logs
	cd $(TEST_RUN_DIR) && ../test_suite

coverage: test
	$(GCOV) -b -n -o $(BUILD_DIR)/coverage main.c
	$(GCOV) -b -n -o $(BUILD_DIR)/coverage/src $(filter src/%.c,$(APP_SOURCES))

coverage-html: test
	mkdir -p $(HTML_REPORT_DIR)
	$(GCOVR) --root . --gcov-executable "$(GCOV)" --html-details $(HTML_REPORT_DIR)/index.html $(BUILD_DIR)/coverage

clean:
	$(RM) -r $(BUILD_DIR)

$(APP_BIN): $(APP_OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(COVERAGE_BIN): $(COVERAGE_OBJECTS)
	$(CC) $(LDFLAGS) --coverage $^ $(LDLIBS) -o $@

# MODIFICATION 1: Link application modules with the test suite
# MODIFICATION 2: Enable coverage for unit tests
$(TEST_BIN): $(TEST_SOURCES) $(TEST_MODULE_OBJECTS) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CRITERION_CFLAGS) $(CFLAGS) $(LDFLAGS) --coverage $^ $(LDLIBS) $(CRITERION_LIBS) -o $@

$(BUILD_DIR)/app/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/coverage/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O0 -g --coverage -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

-include $(APP_OBJECTS:.o=.d) $(COVERAGE_OBJECTS:.o=.d)