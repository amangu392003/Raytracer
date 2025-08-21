CXX = g++
CXXFLAGS = -Wall -std=c++11 -Iinclude -I/usr/include/libconfig++
LDFLAGS = -L/lib64 -lconfig++

SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include
PLUGIN_DIR = plugins

SRCS = src/main.cpp $(wildcard $(SRC_DIR)/**/*.cpp)
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
EXEC = raytracer
all: $(EXEC)

$(EXEC): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $(EXEC)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)/*

fclean: clean
	rm -f output.ppm
	rm -f $(EXEC)

re: fclean all

install:
	cp $(EXEC) /usr/local/bin/$(EXEC)

.PHONY: all clean fclean re install
