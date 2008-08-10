#Edit here if needed
PROG=xml_parser_example
####################

CC=g++
CPPPLAGS+=-Wall -Werror -g -I/usr/include 
CPPFLAGS+=-DXML_OK $(shell pkg-config --cflags libxml-2.0)
LDFLAGS+=-L/usr/lib $(shell pkg-config --libs libxml-2.0)
LDLIBS=
#-lGL -lGLU -lglut -lXmu

SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

default: all

#Edit here if needed
$(PROG):$(OBJECTS)
	$(CC) $(LDFLAGS) $(LDLIBS) -o $(PROG) $(OBJECTS) 
####################

all:	$(PROG)
clean:
	rm -f $(PROG) $(OBJECTS) *~
%.o:	%.C
	$(CC) $(CPPFLAGS) -o $@ -c $<

