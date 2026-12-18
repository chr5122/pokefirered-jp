PYTHON ?= python3
AGBCC ?= agbcc
FR_ROM ?= baseroms/firered.gba
LG_ROM ?= baseroms/leafgreen.gba
-include local.mk

.PHONY: all firered leafgreen test
all: firered leafgreen

firered:
	$(PYTHON) -B tools/build.py firered "$(FR_ROM)" --agbcc "$(AGBCC)"

leafgreen:
	$(PYTHON) -B tools/build.py leafgreen "$(LG_ROM)" --agbcc "$(AGBCC)"

test:
	$(PYTHON) -B -m unittest discover -s tests -v
