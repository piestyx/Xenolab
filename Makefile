AS = as
LD = ld
ASFLAGS = --64
LDFLAGS = -static -z noexecstack --fatal-warnings
VERSION = v1.0
PACKAGE = xenolab-$(VERSION)-linux-x86_64
OBJ = build/main.o build/world.o build/specimen.o build/x11.o build/signal.o
INCLUDES = src/engine.inc src/log.inc src/draw.inc src/ui.inc src/screens.inc src/radio.inc src/start.inc
FLIGHTS = $(addprefix docs/flights/,42.xlog 18.xlog breach.xlog second-chance.xlog graft.xlog)
MANUAL = docs/README.md docs/display.md docs/flight-tests.md docs/recording.md docs/world.md \
         docs/graft.png docs/habitat.png docs/slide-42.png docs/trace.png docs/twin-well.png
ART = $(addprefix docs/assets/,xenolab.svg xenolab.png xenolab-dark.svg xenolab-dark.png xenolab-light.svg) \
      $(addprefix docs/large/,xenolab.png xenolab-dark.png xenolab-light.png xenolab-dark.jpg xenolab-light.jpg)
SOURCES = $(OBJ:build/%.o=src/%.s) $(INCLUDES) src/icon.inc
TESTS = tests/display.py tests/game.py tests/test_world.py tests/lens.s tests/world.s

.PHONY: all play test clean check-elf balance sweep dist
all: xenolab
play: xenolab
	./xenolab
xenolab: $(OBJ)
	$(LD) $(LDFLAGS) -o $@ $^
build:
	mkdir -p $@
build/%.o: src/%.s Makefile | build
	$(AS) $(ASFLAGS) -o $@ $<
build/main.o: $(INCLUDES)
build/x11.o: src/icon.inc

check-elf: xenolab
	@set -e; headers=$$(LC_ALL=C readelf -lWd xenolab); imports=$$(nm -u xenolab); \
	  test -z "$$imports"; \
	  case "$$headers" in \
	    *INTERP*|*DYNAMIC*|*RWE*|*NEEDED*) echo "Unexpected ELF dependency or permissions"; exit 1;; \
	    *GNU_STACK*) ;; \
	    *) echo "Missing stack declaration"; exit 1;; \
	  esac
	@test "$$(./xenolab --version)" = "Xenolab $(VERSION)"
	@echo "PASS  $(VERSION) static ELF with no imports and a non-executable stack"
build/test_world: tests/world.s build/world.o
	$(AS) $(ASFLAGS) -o build/test_world.o tests/world.s
	$(LD) $(LDFLAGS) -o $@ build/test_world.o build/world.o
build/test_lens: tests/lens.s build/specimen.o build/signal.o
	$(AS) $(ASFLAGS) -o build/test_lens.o tests/lens.s
	$(LD) $(LDFLAGS) -o $@ build/test_lens.o build/specimen.o build/signal.o
test: xenolab check-elf build/test_world build/test_lens
	./build/test_lens
	@echo "PASS  1000 microscope and 40 receiver boundary checks"
	python3 tests/test_world.py
	python3 tests/game.py
	@for flight in $(FLIGHTS); do ./xenolab --replay "$$flight" >/dev/null || exit 1; done
	@echo "PASS  bundled flights"
balance: xenolab
	python3 tests/game.py --balance
sweep: build/test_world
	python3 tests/test_world.py --sweep

# Normalise timestamps, permissions and ownership for clean rebuild comparisons.
dist: test
	tar --format=ustar --mtime=@0 --numeric-owner --owner=0 --group=0 \
		--mode='u+rwX,go+rX,go-w' --use-compress-program='gzip -n' \
		--transform='s,^,$(PACKAGE)/,' -cf build/$(PACKAGE).tar.gz \
		xenolab README.md Makefile $(MANUAL) $(ART) $(FLIGHTS) $(SOURCES) $(TESTS)
	cd build && sha256sum $(PACKAGE).tar.gz > $(PACKAGE).tar.gz.sha256
clean:
	$(RM) $(OBJ) build/test_world build/test_world.o build/test_lens build/test_lens.o xenolab
	$(RM) build/$(PACKAGE).tar.gz build/$(PACKAGE).tar.gz.sha256
