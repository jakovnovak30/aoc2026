binaries := $(basename $(wildcard *.cpp))
objs := $(addsuffix .o, $(binaries))

%: %.cpp
	g++ -DDEBUG $< -o $@ -g

all: $(binaries)

clean:
	rm -f $(binaries)
