TARGET = NEVS_Store
OBJS = main.o

LIBS = -lm -lpspdebug -lpspdisplay -lpspge -lpspctrl -lpspgu -lpspkernel

CFLAGS = -O2 -G0 -Wall
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

CC = psp-gcc
CXX = psp-g++
LD = psp-gcc
AR = psp-ar

PSPDEV = $(shell psp-config --pspdev-path)
PSPSDK = $(shell psp-config --pspsdk-path)

include $(PSPSDK)/lib/build.mak

# Принудительная сборка EBOOT.PBP
all: $(TARGET).elf
 psp-strip $(TARGET).elf -o $(TARGET).strip.elf
 psp-fixup-imports $(TARGET).strip.elf
 psp-prxgen $(TARGET).strip.elf $(TARGET).prx
 mksfoex -d MEMSIZE=1 "NEVS Store" PARAM.SFO
 pack-pbp EBOOT.PBP PARAM.SFO NULL \
  NULL NULL NULL NULL $(TARGET).prx NULL
