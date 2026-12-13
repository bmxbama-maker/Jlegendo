CXX ?= g++
SDL_CFLAGS ?= $(shell sdl2-config --cflags)
SDL_LIBS ?= $(shell sdl2-config --libs)
IM = vendor/imgui
CPPFLAGS += -Ivendor -I$(IM) -I$(IM)/backends $(SDL_CFLAGS)
CXXFLAGS += -std=c++17 -O1 -MMD -MP
SOURCES = main.cpp menu.cpp $(IM)/imgui.cpp $(IM)/imgui_draw.cpp $(IM)/imgui_tables.cpp $(IM)/imgui_widgets.cpp $(IM)/backends/imgui_impl_sdl2.cpp $(IM)/backends/imgui_impl_sdlrenderer2.cpp
OBJECTS = $(SOURCES:.cpp=.o)
magic-ui: $(OBJECTS)
	$(CXX) $(OBJECTS) $(SDL_LIBS) -o $@
check: magic-ui
	SDL_VIDEODRIVER=dummy ./magic-ui --test
-include $(OBJECTS:.o=.d)
.PHONY: check
test-controls: test.cpp menu.o $(IM)/imgui.o $(IM)/imgui_draw.o $(IM)/imgui_tables.o $(IM)/imgui_widgets.o
	$(CXX) -std=c++17 -I$(IM) $^ -o $@
	./test-controls
.PHONY: test-controls
