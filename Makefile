SRC_DIR := ./src
ASSETS_DIR := ./assets
DEST_DIR := ./out
FILENAME := bvlc

CXXC := g++
CXXFLAGS := -fPIC -Wall -Wextra -O3 -I. -I/usr/include/qt6
LIBS := -lQt6Core -lQt6Gui -lQt6Widgets -lQt6Multimedia -lQt6MultimediaWidgets

MOC := /usr/lib/qt6/moc

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
MOCS := $(patsubst $(SRC_DIR)/%.cpp,$(DEST_DIR)/moc_%.cpp,$(SRCS))
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(DEST_DIR)/%.o,$(MOCS))
ASSETS := $(wildcard $(ASSETS_DIR)/*)
ASSETS_OBJS := $(patsubst $(ASSETS_DIR)/%,$(DEST_DIR)/asset_%.o,$(ASSETS))

.PHONY: run build clean

run: build
	$(DEST_DIR)/$(FILENAME)

build: $(DEST_DIR) $(DEST_DIR)/$(FILENAME)

clean:
	rm -rf $(DEST_DIR)

$(DEST_DIR):
	mkdir -p $@

$(DEST_DIR)/$(FILENAME): $(MOCS) $(OBJS) $(ASSETS_OBJS)
	$(CXXC) $(CXXFLAGS) $(OBJS) $(ASSETS_OBJS) -o $@ $(LIBS)

$(DEST_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXXC) -c $(CXXFLAGS) $< -o $@

$(DEST_DIR)/moc_%.cpp: $(SRC_DIR)/%.cpp
	$(MOC) --compiler-flavor unix -f $^ -o $@ $^

$(DEST_DIR)/asset_%.o: $(ASSETS_DIR)/%
	ld -r -b binary -o $@ $<
