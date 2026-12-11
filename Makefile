CC ?= cc
CPPFLAGS ?= -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
SANITIZER_FLAGS ?= -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer
TARGET = sds_demo
TEST = test_sds
.PHONY: all test sanitize clean
all: $(TARGET)
$(TARGET): src/main.c src/sds.c include/sds.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/sds.c -o $@
$(TEST): tests/test_sds.c src/sds.c include/sds.h
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_sds.c src/sds.c -o $@
test: $(TEST)
	./$(TEST)
sanitize:
	$(CC) $(CPPFLAGS) -std=c11 -Wall -Wextra -Wpedantic -Werror $(SANITIZER_FLAGS) tests/test_sds.c src/sds.c -o $(TEST)-san
	./$(TEST)-san
	rm -f $(TEST)-san
clean:
	rm -f $(TARGET) $(TEST) $(TEST)-san
