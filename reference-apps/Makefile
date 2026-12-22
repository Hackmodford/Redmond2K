.PHONY: all gtk2 gtk3 gtk4 qt6

all: gtk2 gtk3 gtk4 qt6

gtk2: build/gtk2
gtk3: build/gtk3
gtk4: build/gtk4
qt6: build/qt6

build:
	mkdir -p $@

build/gtk2: gtk.c | build
	flags=$$($(PKG_CONFIG) --cflags --libs gtk+-2.0) && $(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $$flags -o $@

build/gtk3: gtk.c | build
	flags=$$($(PKG_CONFIG) --cflags --libs gtk+-3.0) && $(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $$flags -o $@

build/gtk4: gtk.c | build
	flags=$$($(PKG_CONFIG) --cflags --libs gtk4) && $(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $$flags -o $@

build/qt6: qt.cpp | build
	flags=$$($(PKG_CONFIG) --cflags --libs Qt6Widgets) && $(CXX) $(CPPFLAGS) -std=c++17 $(CXXFLAGS) $< $(LDFLAGS) $$flags -o $@

PKG_CONFIG ?= pkg-config
