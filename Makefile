binaries := $(basename $(wildcard *.cpp))
objs := $(addsuffix .o, $(binaries))

%: %.cpp
	g++ $< -o $@ -g

all: $(binaries)

clean:
	rm -f $(binaries)
