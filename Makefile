SRC_DIR := ./src
ASSETS_DIR := ./assets
DEST_DIR := ./out
FILENAME := bvlc

CXXC := g++
CXXFLAGS := -fPIC -Wall -Wextra -O3 -I/usr/include/qt6
LIBS := -lQt6Core -lQt6Gui -lQt6Widgets -lQt6Multimedia -lQt6MultimediaWidgets

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
ASSETS := $(wildcard $(ASSETS_DIR)/*)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(DEST_DIR)/%.o,$(SRCS))
ASSETS_OBJS := $(patsubst $(ASSETS_DIR)/%,$(DEST_DIR)/asset_%.o,$(ASSETS))

.PHONY: run build clean

run: build
	$(DEST_DIR)/$(FILENAME)

build: $(DEST_DIR) $(DEST_DIR)/$(FILENAME)

clean:
	rm -rf $(DEST_DIR)

$(DEST_DIR):
	mkdir -p $@

$(DEST_DIR)/$(FILENAME): $(OBJS) $(ASSETS_OBJS)
	$(CXXC) $(CXXFLAGS) $^ -o $@ $(LIBS)

$(DEST_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXXC) -c $(CXXFLAGS) $< -o $@

$(DEST_DIR)/asset_%.o: $(ASSETS_DIR)/%
	ld -r -b binary -o $@ $<
