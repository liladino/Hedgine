
.DEFAULT_GOAL := all

CC = gcc
CFLAGS = -std=c23 -D_DEFAULT_SOURCE -Wall -Wextra -pedantic -MMD -MP
INC_DIR = headers

ifdef DEBUG
CFLAGS += -g -DDEBUG
endif

# Custom network:
# make opt NNUE=1 NNUE_NET=../nnue/data/other.bin
ifdef NNUE
NNUE_NET ?= ../nnue/data/full_psq.bin
CFLAGS += -DUSE_NNUE -DNNUE_EMBED_FILE='"$(NNUE_NET)"'
endif

ifdef BENCH
CFLAGS += -O3 -DBENCH
endif

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)
TARGET = hedgine
FLAGS_STAMP = .cflags

.PHONY: all mingwall debug opt0 opt1 opt2 opt3 opt rpi \
        profiling release clean FORCE

# Standard build
all: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

# Windows build (MinGW)
mingwall: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^ -lws2_32

# Debug build
debug: CFLAGS += -g3 -DDEBUG
debug: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

# Optimization levels
opt0: CFLAGS += -O0
opt0: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

opt1: CFLAGS += -O1
opt1: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

opt2: CFLAGS += -O2
opt2: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

opt3: CFLAGS += -O3
opt3: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

# Native architecture optimization
opt: CFLAGS += -O3 -march=native
opt: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

# Raspberry Pi 2 (Cortex-A7)
rpi: CFLAGS += -O3 -mcpu=cortex-a7 -mfpu=neon-vfpv4
rpi: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

# Android / Termux – AArch64, 64 bit
android: CFLAGS += -O3 -mcpu=native
android: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

# NNUE-specific optimization
nnue.o: CFLAGS += -ffast-math

# Rebuild NNUE object when the embedded network changes
ifdef NNUE
nnue.o: $(NNUE_NET)
endif

# Profiling build
profiling: CFLAGS += -pg -O3 -march=native

ifeq ($(OS),Windows_NT)
profiling: LDFLAGS += -Wl,--disable-dynamicbase,--disable-high-entropy-va
endif

profiling: $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET) $^

# Release build
release: CFLAGS += -O3 -Werror
release: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $^

# Track compiler and compiler flag changes
$(FLAGS_STAMP): FORCE
	@printf '%s\n' '$(CC) $(CFLAGS)' | cmp -s - $@ || \
	 printf '%s\n' '$(CC) $(CFLAGS)' > $@

FORCE:

# Object compilation
%.o: %.c $(FLAGS_STAMP)
	$(CC) $(CFLAGS) -c $< -o $@

# Cleanup
clean:
	rm -f $(OBJS) $(DEPS) *.out $(TARGET) $(TARGET).exe $(FLAGS_STAMP)

# Automatically generated header dependencies
-include $(DEPS)
