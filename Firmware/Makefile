PROJECT_NAME	= SmartKarshakFirmware
FWVER			= F1.06
HWVER			= H0.1

PROGRAM=$(PROJECT_NAME)--$(HWVER)-$(FWVER)

FLASH_SIZE = 4MB
FLASH_MODE = dio
FLASH_SPEED = 40

EXTRA_COMPONENTS=extras/jsmn extras/dhcpserver

EXTRA_CFLAGS = -DFWVER="\""$(FWVER)"\"" -DHWVER="\""$(HWVER)"\""

ESPPORT = /dev/ttyUSB0
ESPBAUD	= 230400
CROSS = ../xtensa-lx106-elf-Linux/bin/xtensa-lx106-elf-
ESPTOOL = ../esptool/esptool.py

include ../ESP-OPEN-RTOS/common.mk
