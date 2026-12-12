TARGET = NEVS_Store
OBJS = main.o
LIBS = -lm -lpspdebug -lpspdisplay -lpspge -lpspctrl -lpspgu -lpspkernel
CFLAGS = -O2 -G0 -Wall -Wl,-z,max-page-size=128
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
CC = psp-gcc
CXX = psp-g++
LD = psp-gcc
AR = psp-ar
PSPDEV = $(shell psp-config --pspdev-path)
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
