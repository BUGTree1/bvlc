SRC_DIR := ./src
DEST_DIR := ./out
FILENAME := bvlc

CXXC := g++
CXXFLAGS := -fPIC -Wall -Wextra -O3 -I/usr/include/qt6
LIBS := -lQt6Core -lQt6Widgets

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(DEST_DIR)/%.o,$(SRCS))

.PHONY: run build clean

run: build
	$(DEST_DIR)/$(FILENAME)

build: $(DEST_DIR) $(DEST_DIR)/$(FILENAME)

clean:
	rm -rf $(DEST_DIR)

$(DEST_DIR):
	mkdir -p $@

$(DEST_DIR)/$(FILENAME): $(OBJS)
	$(CXXC) $(CXXFLAGS) $^ -o $@ $(LIBS)

$(DEST_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXXC) -c $(CXXFLAGS) $< -o $@
