CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LIBS = -lcrypto
TARGET = password_security
SOURCES = main.c authentication.c password.c storage.c account.c activity.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET) users.dat activity.log

.PHONY: all clean
