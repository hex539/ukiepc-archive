-include config.mk

CFLAGS   += -DVERSION="\"$(VERSION)\""
CXXFLAGS += -DVERSION="\"$(VERSION)\""

CXXFLAGS += -std=c++11

TARGET = checker

CHKOBJS = $(addsuffix $(OBJEXT),libchecktestdata parse lex parsetype)
OBJECTS = $(CHKOBJS)

PARSER_GEN = lex.cc scannerbase.h parse.cc parserbase.h

build: $(TARGET)

libchecktestdata.o: %.o: %.cc %.hpp parser.h

$(TARGET): CPPFLAGS += $(BOOST_CPPFLAGS)
$(TARGET): LDFLAGS  += $(BOOST_LDFLAGS) $(STATIC_LINK_START) $(LIBGMPXX) $(BOOST_REGEX_LIB) $(STATIC_LINK_END)
$(TARGET): LDFLAGS := $(filter-out -pie,$(LDFLAGS))
$(TARGET): $(TARGET).cc $(CHKOBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	-rm -f $(TARGET) $(OBJECTS)
