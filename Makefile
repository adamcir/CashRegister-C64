TARGET := cashregister.prg
DISK := cashregister.d64
DISK_NAME := CASHREGISTER
DISK_ID := 64
LEGACY_TARGET := Pokladna_C64.prg
SRC := main.c
CC := cl65
CLFLAGS := -t c64
C1541 := c1541

.PHONY: all build disk clean

all: build

build: $(TARGET) $(DISK)

$(TARGET): $(SRC)
	$(CC) $(CLFLAGS) -o $@ $<

$(DISK): $(TARGET)
	rm -f $@
	$(C1541) -format "$(DISK_NAME),$(DISK_ID)" d64 $@ -write $(TARGET) cashregister

disk: $(DISK)

clean:
	rm -f $(TARGET) $(DISK) $(LEGACY_TARGET) main.o
