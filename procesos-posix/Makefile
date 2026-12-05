CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L
PROGRAMAS = PA PB PC PD Manager BackupWorker

all: $(PROGRAMAS)

$(filter-out BackupWorker,$(PROGRAMAS)): %: %.c
	$(CC) $(CFLAGS) -o $@ $<

BackupWorker: BackUp.c
	$(CC) $(CFLAGS) -o $@ $<

start: all
	mkdir -p estudiantes backup
	./Manager

clean:
	rm -f $(PROGRAMAS) log.txt
	rm -rf estudiantes backup

.PHONY: all start clean
