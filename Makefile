CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
LDLIBS ?= -lz
PSPDEV ?= /usr/local/pspdev

CHART_SRCS := src/chart/chart_writer.c src/chart/chart_reader.c
PARSER_SRCS := src/parser/osu_parser.c
CONVERTER_SRCS := src/converter/chart_converter.c
LOADER_SRCS := src/loader/zip_reader.c src/loader/osz_loader.c src/loader/file_manager.c

.PHONY: all pc test clean psp psp-clean

all: pc
pc: chart_converter chart_test

chart_converter: tools/chart_converter.c $(CHART_SRCS) $(PARSER_SRCS) $(CONVERTER_SRCS) $(LOADER_SRCS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

chart_test: tests/chart_test.c $(CHART_SRCS) $(PARSER_SRCS) $(CONVERTER_SRCS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

test: chart_test
	./chart_test

psp:
	@PATH="$(PSPDEV)/bin:$$PATH" command -v psp-config >/dev/null 2>&1 || { echo "PSPDEV/PSPSDK is not installed"; exit 1; }
	PATH="$(PSPDEV)/bin:$$PATH" $(MAKE) -f Makefile.psp clean all
	@test -s Osu2DJMAX.prx

clean:
	rm -f chart_converter chart_test chart.bin chart_test.bin Osu2DJMAX.prx EBOOT.PBP

psp-clean:
	PATH="$(PSPDEV)/bin:$$PATH" $(MAKE) -f Makefile.psp clean
