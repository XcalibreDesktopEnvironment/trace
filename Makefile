CXX := g++
CXXFLAGS := -w -O0
SOURCES := main.cpp
OBJECTS := $(SOURCES:main.cpp=main.o)
LIBS := 
PREFIX ?= /usr/local
	
clean:
	@rm -f trace main.o a.out

rebuild: clean trace


install: trace
	install -Dm755 trace $(DESTDIR)$(PREFIX)/bin/trace

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/trace

main.o: main.cpp
	$(CXX) -c $(CXXFLAGS) $< -o $@

trace: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) $(LIBS) -o trace

all: clean rebuild trace
	clear

.PHONY: clean rebuild trace
