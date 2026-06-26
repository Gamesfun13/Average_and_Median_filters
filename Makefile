CC = gcc
CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lm

# Source files
COMMON_SRCS = average.c median.c
MAIN_PEPPER_SRCS = main_pepper.c $(COMMON_SRCS)
MAIN_SIMPLE_SRCS = main_simple.c $(COMMON_SRCS)

# Object files
COMMON_OBJS = $(COMMON_SRCS:.c=.o)
MAIN_PEPPER_OBJS = $(MAIN_PEPPER_SRCS:.c=.o)
MAIN_SIMPLE_OBJS = $(MAIN_SIMPLE_SRCS:.c=.o)

# Targets
TARGETS = main_pepper main_simple

# Default target
all: $(TARGETS)

# Build main_pepper (processes Pepper.bmp with both filters)
main_pepper: $(MAIN_PEPPER_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built $@ - run with: ./main_pepper [average|median]"

# Build main_simple (demonstration with test data)
main_simple: $(MAIN_SIMPLE_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built $@ - run with: ./main_simple"

# Pattern rule for object files
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Run specific filter on Pepper.bmp
run_average: main_pepper
	@echo "Running averaging filter..."
	./main_pepper average

run_median: main_pepper
	@echo "Running median filter..."
	./main_pepper median

run_both: main_pepper
	@echo "Running both filters..."
	./main_pepper

# Run simple demonstration
run_simple: main_simple
	@echo "Running simple demonstration..."
	./main_simple

# Clean build artifacts
clean:
	rm -f $(TARGETS) *.o
	@echo "Cleaned build artifacts"

# Clean all generated files (including output BMPs)
clean_all: clean
	rm -f *.bmp
	@echo "Cleaned all generated files"

# Rebuild everything
rebuild: clean all

# Install (copy to parent directory)
install: all
	cp $(TARGETS) ..
	@echo "Installed executables to parent directory"

.PHONY: all clean clean_all rebuild install run_average run_median run_both run_simple