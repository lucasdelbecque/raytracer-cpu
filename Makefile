CXX      = g++
CXXFLAGS = -std=c++17 -O3 -march=native -Wall -Wextra -pthread
TARGET   = raytracer
SRC      = src/main.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC) src/*.h
	$(CXX) $(CXXFLAGS) -I src -o $(TARGET) $(SRC)

# Compile & render → output/render.ppm
run: all
	mkdir -p output
	./$(TARGET) > output/render.ppm
	@echo "Saved to output/render.ppm"

# Convert to PNG (requires ImageMagick)
png: run
	convert output/render.ppm output/render.png
	@echo "Saved to output/render.png"

clean:
	rm -f $(TARGET) output/render.ppm output/render.png
