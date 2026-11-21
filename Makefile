.PHONY: all build upload run monitor clean test

BOARD ?= seeed_xiao_esp32_s3_plus
PIO ?= pio

all: run monitor

build:
	$(PIO) run -e $(BOARD)

upload:
	$(PIO) run -e $(BOARD) -t upload

monitor:
	$(PIO) device monitor -e $(BOARD)

run: upload
	$(PIO) device monitor -e $(BOARD)

clean:
	$(PIO) run -e $(BOARD) -t clean

test:
	$(PIO) test -e $(BOARD)
