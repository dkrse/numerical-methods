HC       = ghc
HCFLAGS  = -Wall -O2

SRCDIR   = src
BUILDDIR = build

SRCS     = $(wildcard $(SRCDIR)/*.hs)
TARGETS  = $(patsubst $(SRCDIR)/%.hs, $(BUILDDIR)/%, $(SRCS))

all: $(TARGETS)

$(BUILDDIR)/%: $(SRCDIR)/%.hs | $(BUILDDIR)
	$(HC) $(HCFLAGS) -o $@ $< -odir $(BUILDDIR) -hidir $(BUILDDIR)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

clean:
	rm -rf $(BUILDDIR)

.PHONY: all clean
