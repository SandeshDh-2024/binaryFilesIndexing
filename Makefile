INCLUDE_DIRS := Includes
CC 			 := g++
CFLAGS 		 := -I$(INCLUDE_DIRS) -std=c++17

OBJS 		 := customErrorClass.o geneBank.o mainSamples.o
DEPS 		 := ${INCLUDE_DIRS}/customErrorClass.h

.PHONY: clean all

all: $(OBJS) geneRecords

clean:
	rm -f $(OBJS) geneRecords sorted_samples.bin

customErrorClass.o: customErrorClass.cpp ${DEPS}
	$(CC) -c -o $@ $(CFLAGS) $<

geneBank.o: geneBank.cpp ${DEPS}
	$(CC) -c -o $@ $(CFLAGS) $<

mainSamples.o: mainSamples.cpp ${DEPS}
	$(CC) -c -o $@ $(CFLAGS) $<

geneRecords: $(OBJS)
	$(CC) -o $@ $^ $(CFLAGS)