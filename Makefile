
TARGET = NEVS_Store
OBJS = main.o

# Добавили -L$(PSPDEV)/psp/lib, чтобы компилятор нашел библиотеку
LIBS = -L$(PSPDEV)/psp/lib -losl -lpng -lz -lm -lpspdebug -lpspdisplay -lpspge -lpspctrl -lpspnet -lpspnet_inet -lpspnet_apctl -lpspnet_resolver -lpsputility -lpspkernel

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
