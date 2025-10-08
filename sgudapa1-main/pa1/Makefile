#------------------------------------------------------------------------------
#  Makefile for List ADT
#------------------------------------------------------------------------------

EXECUTABLE := ListTest
EXEOBJ     := $(EXECUTABLE).o
EXESRC     := $(EXECUTABLE).c

ADT        := List
ADTOBJ     := $(ADT).o
ADTSRC     := $(ADT).c
ADT_H      := $(ADT).h

CC     := gcc
CFLAGS := -std=c17 -Wall -Wextra -Wpedantic -g
LD     := gcc
LDFLAGS:= -std=c17 -Wall

.PHONY: all clean check

all: $(EXECUTABLE)

$(EXECUTABLE): $(EXEOBJ) $(ADTOBJ)
	$(LD) $(LDFLAGS) -o $@ $(EXEOBJ) $(ADTOBJ)

$(EXEOBJ): $(EXESRC) $(ADT_H)
	$(CC) $(CFLAGS) -c $(EXESRC)

$(ADTOBJ): $(ADTSRC) $(ADT_H)
	$(CC) $(CFLAGS) -c $(ADTSRC)

clean:
	rm -f $(EXECUTABLE) $(EXEOBJ) $(ADTOBJ)

check: $(EXECUTABLE)
	valgrind --leak-check=full ./$(EXECUTABLE)

