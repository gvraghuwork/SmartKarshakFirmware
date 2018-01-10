PROJECT_NAME	= SmartKarshakFirmware
VER				= 1.05

PROGRAM=$(PROJECT_NAME)-$(VER)

FLASH_SIZE = 4MB
FLASH_MODE = dio
FLASH_SPEED = 40

EXTRA_COMPONENTS=extras/jsmn extras/dhcpserver

ESPPORT = /dev/ttyUSB0
CROSS = ../xtensa-lx106-elf-Linux/bin/xtensa-lx106-elf-
ESPTOOL = ../esptool/esptool.py

include ../ESP-OPEN-RTOS/common.mk
