# Compiler and flags
CXX = g++
CXXFLAGS = -O2 -Wextra
INCLUDES = -Idependencies/include -Idependencies/imgui
LIBS = -Ldependencies/lib -lglfw3 -lopengl32 -lgdi32

# Source files
GLAD_SRC = dependencies/lib/glad.c
IMGUI_OBJS = $(wildcard dependencies/obj/*.o)
SRC_FILES = $(wildcard src/*.cpp) # src/main.cpp src/camera.cpp src/shader.cpp src/shared.cpp src/mesh_gen.cpp src/mesh_update.cpp

# Output binary
TARGET = gravity_sim

# Default target
$(TARGET): $(SRC_FILES) $(IMGUI_OBJS)
	$(CXX) $(CXXFLAGS) $(SRC_FILES) $(GLAD_SRC) $(IMGUI_OBJS) $(INCLUDES) $(LIBS) -o $@

# Run the simulator
run: $(TARGET)
	./$(TARGET)

# Compile ImGui objects (run once)
imgui:
	@mkdir -p dependencies/obj
	@for file in dependencies/imgui/*.cpp; do \
		$(CXX) -O3 -c "$$file" -o "dependencies/obj/$$(basename $$file .cpp).o" $(INCLUDES); \
	done
	@echo "ImGui compiled successfully."

# Clean build artifacts
clean:
	rm -f $(TARGET).exe $(TARGET)

# Clean everything including ImGui objects
cleanall: clean
	rm -f dependencies/obj/*.o

.PHONY: run imgui clean cleanall