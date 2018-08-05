PROJECT_NAME	= SmartKarshakFirmware
FWVER			= F2.0.21
HWVER			= H0.1

PROGRAM=$(PROJECT_NAME)--$(HWVER)-$(FWVER)

FLASH_SIZE = 4MB
FLASH_MODE = dio
FLASH_SPEED = 40

EXTRA_COMPONENTS=extras/jsmn extras/dhcpserver extras/paho_mqtt_c

EXTRA_CFLAGS = -DFWVER="\""$(FWVER)"\"" -DHWVER="\""$(HWVER)"\""

ESPPORT = /dev/ttyUSB0
ESPBAUD	= 230400
CROSS = ../xtensa-lx106-elf-Linux/bin/xtensa-lx106-elf-
ESPTOOL = ../esptool/esptool.py

SYSCONF = ./files/sysupdate.cfg
SERIALCONF = ./files/SerialNumber.cfg

include ../ESP-OPEN-RTOS/common.mk
