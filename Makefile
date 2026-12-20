# Which compiler to use
CC = gcc
# Compiler flags
CFLAGS = -I. -O0 -g -Werror=vla
# Final executable
LIBSO = libvm.so
TARGET = vmtest
# Constituent object files
OBJS = vminit.o vmalloc.o vmfree.o utils.o
OBJTEST = vmtest.o

# Default Make recipe
default: $(TARGET)

$(OBJS): %.o : %.c
	@echo "Building corresponding object files from header-source modules"
	$(CC) -c $(CFLAGS) -Wall -fpic $<

$(LIBSO): $(OBJS)
	@echo "Building overall shared object file with previous object files"
	$(CC) -shared $(CFLAGS) -Wall -o $(LIBSO) $(OBJS)

$(TARGET): $(LIBSO) $(OBJTEST)
	@echo "Linking object files into final executable"
	$(CC) $(CFLAGS) -Xlinker -rpath=. -o $(TARGET) $(OBJTEST) -L. -lvm

# Clean recipe: removes all build artifacts
clean:
	@echo "Removing previously built object files"
	$(RM) $(TARGET) $(OBJS) $(LIBSO) $(OBJTEST)
