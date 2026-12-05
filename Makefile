ifeq ($(OS),Windows_NT)
CXX = g++
else
CXX = x86_64-w64-mingw32-g++
RUNNER = env WINEDEBUG=-all MVK_CONFIG_LOG_LEVEL=0 wine
endif

CPPFLAGS = -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_WIN32_WINNT=0x0602
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -O2
LDFLAGS = -static
LDLIBS = -lws2_32 -lmswsock
ARGS ?=

.PHONY: all run run-receiver fmt clean
all: sender.exe receiver.exe

run: sender.exe
	$(RUNNER) ./sender.exe $(ARGS)

run-receiver: receiver.exe
	$(RUNNER) ./receiver.exe $(ARGS)

sender.exe: main.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $< $(LDLIBS) -o $@

receiver.exe: receiver.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $< $(LDLIBS) -o $@

fmt:
	clang-format -i main.cpp receiver.cpp

clean:
	@rm -f sender.exe receiver.exe
