# KallistiOS dbglog sample

TARGET = dbglog.elf
OBJS = main.o

all: rm-elf $(TARGET)

include $(KOS_BASE)/Makefile.rules

clean: rm-elf
	-rm -f $(OBJS)

rm-elf:
	-rm -f $(TARGET)

$(TARGET): $(OBJS)
	kos-cc -o $(TARGET) $(OBJS)

# Flycast で実行
FLYCAST ?= /c/flycast/flycast.exe
run: $(TARGET)
	"$(FLYCAST)" "$(abspath $(TARGET))" &

dist: $(TARGET)
	-rm -f $(OBJS)
	$(KOS_STRIP) $(TARGET)
