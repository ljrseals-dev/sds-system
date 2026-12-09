CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -Iinclude
TARGET  = sds_demo
TEST    = test_sds

.PHONY: all test clean

all: $(TARGET)

$(TARGET): src/main.c src/sds.c
	$(CC) $(CFLAGS) $^ -o $@

test: $(TEST)
	./$(TEST)

$(TEST): tests/test_sds.c src/sds.c
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -f $(TARGET) $(TEST)
