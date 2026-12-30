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
app: $(BUILD)/raster_lab
$(BUILD)/raster_lab: src/main.cpp include/raster.hpp
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(GL_LIBS) -o $@
smoke: app
	xvfb-run -a -s "-screen 0 1024x768x24" $(BUILD)/raster_lab --snapshot $(BUILD)/lines.ppm
	xvfb-run -a -s "-screen 0 1024x768x24" $(BUILD)/raster_lab --house --snapshot $(BUILD)/house.ppm
	python3 tests/frame_check.py $(BUILD)/lines.ppm $(BUILD)/house.ppm
.PHONY: web-test
web-test: $(BUILD)/dump_pixels
	RASTER_DUMP=$(BUILD)/dump_pixels node --test demo/tests/*.test.mjs
$(BUILD)/dump_pixels: tests/dump_pixels.cpp include/raster.hpp
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@
