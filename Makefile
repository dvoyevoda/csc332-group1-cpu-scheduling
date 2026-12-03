CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
SOURCES = main.cpp scheduler.cpp fcfs.cpp sjf.cpp round_robin.cpp

scheduler: $(SOURCES) scheduler.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

.PHONY: clean
clean:
	rm -f scheduler
