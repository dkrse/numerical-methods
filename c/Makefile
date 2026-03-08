CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
LDLIBS  = -lm

SRCDIR  = src
BUILDDIR = build

SRCS    = $(wildcard $(SRCDIR)/*.c)
TARGETS = $(patsubst $(SRCDIR)/%.c, $(BUILDDIR)/%, $(SRCS))

all: $(TARGETS)

$(BUILDDIR)/%: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

clean:
	rm -rf $(BUILDDIR)

.PHONY: all clean
