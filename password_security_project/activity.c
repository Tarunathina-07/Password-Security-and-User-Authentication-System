#include <stdio.h>
#include <time.h>
#include "security.h"

void log_activity(const char *username, const char *action) {
    FILE *file = fopen(LOG_FILE, "a");
    time_t now;
    if (!file) return;
    now = time(NULL);
    fprintf(file, "%s | %s | %s", username, action, ctime(&now));
    fclose(file);
}

void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}
