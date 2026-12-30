CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror
CPPFLAGS ?= -Iinclude
GL_LIBS ?= -lglut -lGL -lGLU
BUILD ?= build
.PHONY: test sanitize app smoke
test: $(BUILD)/raster_tests
	$(BUILD)/raster_tests
$(BUILD)/raster_tests: tests/raster_tests.cpp include/raster.hpp
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@
sanitize:
	$(MAKE) BUILD=build/sanitize CXXFLAGS="-std=c++17 -O1 -g -Wall -Wextra -Wpedantic -Werror -fsanitize=address,undefined -fno-omit-frame-pointer -fno-pie -no-pie" test
