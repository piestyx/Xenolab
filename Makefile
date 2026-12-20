AS = as
LD = ld
ASFLAGS = --64 -march=generic64
LDFLAGS = -static -x -z noexecstack --fatal-warnings
VERSION = v2.0
PACKAGE = xenolab-$(VERSION)-linux-x86_64
OBJ = build/main.o build/world.o build/specimen.o build/x11.o build/signal.o
INCLUDES = src/engine.inc src/log.inc src/draw.inc src/ui.inc src/screens.inc src/radio.inc src/start.inc \
           src/rescue.inc src/deck.inc src/coach.inc src/catalog.inc src/pointer.inc \
           src/journal.inc src/calendar.inc src/daily.inc src/receiver.inc src/echo.inc src/debrief.inc src/sound.inc
FLIGHTS = $(addprefix docs/flights/,42.xlog 18.xlog breach.xlog second-chance.xlog graft.xlog)
MANUAL = docs/README.md docs/display.md docs/flight-tests.md docs/recording.md docs/world.md \
         docs/graft.png docs/habitat.png docs/slide-42.png docs/trace.png docs/twin-well.png \
         docs/deck.png docs/rescues.png docs/daily.png docs/journal.png docs/debrief.png docs/under-ice.png
ART = $(addprefix docs/assets/,xenolab.svg xenolab.png xenolab-dark.svg xenolab-dark.png xenolab-light.svg) \
      $(addprefix docs/large/,xenolab.png xenolab-dark.png xenolab-light.png xenolab-dark.jpg xenolab-light.jpg)
SOURCES = $(OBJ:build/%.o=src/%.s) $(INCLUDES) src/icon.inc src/pulse.inc src/layout.ld
TESTS = tests/display.py tests/game.py tests/test_world.py tests/catalog.py tests/pointer.py tests/rescues.py \
        tests/daily.py tests/calendar_flights.py tests/debrief.py tests/journal.py \
        tests/lens.s tests/world.s tests/calendar.s tests/mix.s tests/audio.py tests/audio_window.py
# Share an explicit file list so neither archive picks up local flight recordings.
RELEASE_FILES = xenolab README.md Makefile $(MANUAL) $(ART) $(FLIGHTS) $(SOURCES) $(TESTS) tools/player.py

.PHONY: all play test test-window clean check-elf balance sweep player dist
all: xenolab
play: xenolab
	./xenolab
xenolab: $(OBJ) src/layout.ld
	$(LD) $(LDFLAGS) -T src/layout.ld -o $@ $(OBJ)
build:
	mkdir -p $@
build/%.o: src/%.s Makefile | build
	$(AS) $(ASFLAGS) -o $@ $<
build/main.o: $(INCLUDES)
build/x11.o: src/icon.inc src/pulse.inc

check-elf: xenolab
	@set -e; headers=$$(LC_ALL=C readelf -lWd xenolab); imports=$$(nm -u xenolab); \
	  test -z "$$imports"; \
	  case "$$headers" in \
	    *INTERP*|*DYNAMIC*|*RWE*|*NEEDED*) echo "Unexpected ELF dependency or permissions"; exit 1;; \
	    *GNU_STACK*) ;; \
	    *) echo "Missing stack declaration"; exit 1;; \
	  esac
	@test "$$(./xenolab --version)" = "Xenolab $(VERSION)"
	@test "$$(wc -c < xenolab)" -lt 90000 || { echo "Executable exceeds the size budget"; exit 1; }
	@echo "PASS  $(VERSION) static ELF ($$(wc -c < xenolab) bytes) with no imports and a non-executable stack"
build/test_world: tests/world.s build/world.o
	$(AS) $(ASFLAGS) -o build/test_world.o tests/world.s
	$(LD) $(LDFLAGS) -o $@ build/test_world.o build/world.o
build/test_lens: tests/lens.s src/echo.inc build/specimen.o build/signal.o
	$(AS) $(ASFLAGS) -o build/test_lens.o tests/lens.s
	$(LD) $(LDFLAGS) -o $@ build/test_lens.o build/specimen.o build/signal.o
build/test_calendar: tests/calendar.s src/calendar.inc Makefile | build
	$(AS) $(ASFLAGS) -o build/test_calendar.o tests/calendar.s
	$(LD) $(LDFLAGS) -o $@ build/test_calendar.o
build/test_mix: tests/mix.s src/main.s $(INCLUDES) $(filter-out build/main.o,$(OBJ))
	$(AS) $(ASFLAGS) -o build/test_mix.o tests/mix.s
	$(LD) $(LDFLAGS) -e test_mix -o $@ build/test_mix.o $(filter-out build/main.o,$(OBJ))
test: xenolab check-elf build/test_world build/test_lens build/test_calendar build/test_mix
	./build/test_lens
	@echo "PASS  1000 microscope, 40 VHF and 1539 ice scene boundary checks"
	python3 tests/test_world.py
	python3 tests/game.py
	python3 tests/audio.py
	python3 tests/rescues.py
	python3 tests/catalog.py
	python3 tests/debrief.py
	python3 tests/journal.py
	python3 tests/calendar_flights.py
	@for flight in $(FLIGHTS); do ./xenolab --replay "$$flight" >/dev/null || exit 1; done
	@echo "PASS  bundled flights"
test-window: xenolab
	XENOLAB_AUDIO=0 python3 tests/pointer.py
	python3 -B tests/audio_window.py
balance: xenolab
	python3 tests/game.py --balance
	python3 tests/daily.py
sweep: build/test_world
	python3 tests/test_world.py --sweep

# The player ZIP opens at the game. The source archive unpacks into its own folder.
player: test
	python3 tools/player.py build/$(PACKAGE).zip $(RELEASE_FILES)
	cd build && sha256sum $(PACKAGE).zip > $(PACKAGE).zip.sha256
dist: player
	tar --format=ustar --mtime=@0 --numeric-owner --owner=0 --group=0 \
		--mode='u+rwX,go+rX,go-w' --use-compress-program='gzip -n' \
		--transform='s,^,$(PACKAGE)/,' -cf build/$(PACKAGE).tar.gz \
		$(RELEASE_FILES)
	cd build && sha256sum $(PACKAGE).tar.gz > $(PACKAGE).tar.gz.sha256
clean:
	$(RM) build/test_mix build/test_mix.o
	$(RM) build/test_calendar build/test_calendar.o
	$(RM) $(OBJ) build/test_world build/test_world.o build/test_lens build/test_lens.o xenolab
	$(RM) build/$(PACKAGE).tar.gz build/$(PACKAGE).tar.gz.sha256
	$(RM) build/$(PACKAGE).zip build/$(PACKAGE).zip.sha256
