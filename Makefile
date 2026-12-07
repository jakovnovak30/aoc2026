binaries := $(basename $(wildcard *.cpp))
objs := $(addsuffix .o, $(binaries))

%: %.cpp
	g++ $< -o $@ -g -std=c++23

all: $(binaries)

clean:
	rm -f $(binaries)
