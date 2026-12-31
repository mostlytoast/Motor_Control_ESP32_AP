
# ============================================================
# ESP32 PlatformIO + ESP-EMU Docker
# ============================================================

PIO             ?= pio
DOCKER          ?= docker
PYTHON          ?= python3

EMU_IMAGE       ?= esp-emu-local
EMU_VERSION     ?= 1.6.0

ENV             ?= emulator_esp32dev

# WiFi password used by WiFi.softAP().
# Leave empty for an open AP.
WIFI_FW_AP_PASSWORD ?= 12345678

# Emulator network settings
EMU_NET ?= user,net=10.0.2.0/24,hostfwd=tcp::8080-:80
# ============================================================
# Build paths
# ============================================================

BUILD_DIR       := .pio/build/$(ENV)

FIRMWARE        := $(BUILD_DIR)/firmware.bin
FACTORY         := $(BUILD_DIR)/firmware.factory.bin
ELF             := $(BUILD_DIR)/firmware.elf

LITTLEFS        := $(BUILD_DIR)/littlefs.bin
FLASH_IMAGE     := $(BUILD_DIR)/firmware.emu.bin

PARTITIONS_CSV  ?= partitions.csv

# ============================================================
# PlatformIO environment -> ESP-EMU chip
# ============================================================

CHIP_esp32dev                  := esp32
CHIP_esp32s3                   := esp32s3
CHIP_seeed-xiao-esp32-c5       := esp32c5

CHIP            := $(CHIP_$(ENV))

.DEFAULT_GOAL := help

.PHONY: help list build buildfs merge emulator docker-build run clean rebuild verify

# ============================================================
# Help
# ============================================================

help:
	@echo ""
	@echo "ESP32 PlatformIO + ESP-EMU"
	@echo "----------------------------------------"
	@echo ""
	@echo "Build:"
	@echo "  make build ENV=emulator_esp32dev"
	@echo "  make buildfs ENV=emulator_esp32dev"
	@echo "  make merge ENV=emulator_esp32dev"
	@echo ""
	@echo "Emulator:"
	@echo "  make docker-build"
	@echo "  make emulator ENV=emulator_esp32dev"
	@echo "  make run ENV=emulator_esp32dev"
	@echo "  make run ENV=emulator_esp32s3"
	@echo "  make run ENV=emulator_seeed-xiao-esp32-c5"
	@echo ""
	@echo "Maintenance:"
	@echo "  make clean ENV=emulator_esp32dev"
	@echo "  make rebuild ENV=emulator_esp32dev"
	@echo "  make verify ENV=emulator_esp32dev"
	@echo "  make list"
	@echo ""

# ============================================================
# List environments
# ============================================================

list:
	@echo "Available environments:"
	@grep -E '^\[env:' platformio.ini

# ============================================================
# Build firmware
# ============================================================

build:
	$(PIO) run -e $(ENV)

# ============================================================
# Build LittleFS
# ============================================================

buildfs:
	$(PIO) run -e $(ENV) -t buildfs

# ============================================================
# Merge firmware + LittleFS
#
# firmware.factory.bin is treated as a complete flash image.
# It must already contain the bootloader, partition table,
# and application at their correct offsets.
#
# IMPORTANT:
# Place the factory image at 0x0, NOT 0x1000.
# ============================================================

merge: build
	@echo ""
	@echo "Building LittleFS filesystem..."
	$(PIO) run -e $(ENV) -t buildfs

	@test -f "$(FACTORY)" || \
		(echo "ERROR: Missing firmware.factory.bin"; exit 1)

	@test -f "$(LITTLEFS)" || \
		(echo "ERROR: Missing littlefs.bin"; exit 1)

	@test -f "$(PARTITIONS_CSV)" || \
		(echo "ERROR: Missing partition CSV: $(PARTITIONS_CSV)"; exit 1)

	@echo ""
	@echo "Checking factory image..."

	@xxd -l 16 -s 0x1000 "$(FACTORY)"

	@echo ""
	@echo "Finding LittleFS partition offset..."

	@FS_OFFSET=$$($(PYTHON) scripts/get_fs_offset.py "$(PARTITIONS_CSV)") || exit 1; \
	echo "LittleFS offset: $$FS_OFFSET"; \
	echo ""; \
	echo "Merging factory image and filesystem..."; \
	$(PIO) pkg exec -p tool-esptoolpy -- esptool \
		--chip $(CHIP) \
		merge-bin \
		-o "$(FLASH_IMAGE)" \
		0x0 "$(FACTORY)" \
		"$$FS_OFFSET" "$(LITTLEFS)" || exit 1; \
	echo ""; \
	echo "Created $(FLASH_IMAGE)"

# ============================================================
# Verify merged image
# ============================================================

verify:
	@test -f "$(FLASH_IMAGE)" || \
		(echo "ERROR: Missing $(FLASH_IMAGE). Run make merge first."; exit 1)

	@echo ""
	@echo "Verifying ESP32 flash image"
	@echo "----------------------------------------"

	@echo ""
	@echo "Factory image header at 0x1000:"
	@xxd -l 16 -s 0x1000 "$(FACTORY)"

	@echo ""
	@echo "Merged image header at 0x1000:"
	@xxd -l 16 -s 0x1000 "$(FLASH_IMAGE)"

	@echo ""
	@echo "Merged image header at 0x2000:"
	@xxd -l 16 -s 0x2000 "$(FLASH_IMAGE)"

	@echo ""
	@echo "Image size:"
	@ls -lh "$(FLASH_IMAGE)"

	@echo ""
	@echo "Verification complete."

# ============================================================
# Build emulator Docker image
# ============================================================

docker-build:
	$(DOCKER) build \
		-f Dockerfile.esp-emu \
		--build-arg ESP_EMU_VERSION=$(EMU_VERSION) \
		-t $(EMU_IMAGE) .

# ============================================================
# Run emulator
# ============================================================

emulator:
	@test -n "$(CHIP)" || \
		(echo "ERROR: Unknown environment: $(ENV)"; exit 1)

	@test -f "$(FLASH_IMAGE)" || \
		(echo "ERROR: Missing firmware.emu.bin. Run make merge first."; exit 1)

	@test -f "$(ELF)" || \
		(echo "ERROR: Missing firmware.elf"; exit 1)

	@echo ""
	@echo "Starting ESP-EMU"
	@echo "----------------------------------------"
	@echo "Environment: $(ENV)"
	@echo "Chip:        $(CHIP)"
	@echo "Firmware:    $(FLASH_IMAGE)"
	@echo "Network:     $(EMU_NET)"
	@echo "----------------------------------------"
	@echo ""

	$(DOCKER) run --rm -it \
		--name esp-emu \
		-p 127.0.0.1:8080:8080 \
		-v "$(CURDIR)/$(BUILD_DIR):/firmware:ro" \
		$(EMU_IMAGE) \
		--chip $(CHIP) \
		--firmware /firmware/firmware.emu.bin \
		--elf /firmware/firmware.elf \
		--net "$(EMU_NET)" \
		--wifi-fw-ap-password "$(WIFI_FW_AP_PASSWORD)"


# ============================================================
# Build and run
# ============================================================

run: merge
	$(MAKE) emulator ENV=$(ENV)

# ============================================================
# Clean
# ============================================================

clean:
	$(PIO) run -e $(ENV) -t clean

# ============================================================
# Rebuild and run
# ============================================================

rebuild:
	$(PIO) run -e $(ENV) -t clean
	$(MAKE) run ENV=$(ENV)
