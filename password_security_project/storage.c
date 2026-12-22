#include <stdio.h>
#include <string.h>
#include "security.h"

typedef struct {
    char username[USERNAME_LEN];
    unsigned char salt[SALT_LEN];
    unsigned char hash[HASH_LEN];
} UserRecord;

int save_user(const char *username, const unsigned char *salt,
              const unsigned char *hash) {
    FILE *file = fopen(USERS_FILE, "ab");
    UserRecord record;
    if (!file) return 0;

    memset(&record, 0, sizeof record);
    strncpy(record.username, username, USERNAME_LEN - 1);
    memcpy(record.salt, salt, SALT_LEN);
    memcpy(record.hash, hash, HASH_LEN);

    int ok = fwrite(&record, sizeof record, 1, file) == 1;
    fclose(file);
    return ok;
}

int find_user(const char *username, unsigned char *salt,
              unsigned char *hash) {
    FILE *file = fopen(USERS_FILE, "rb");
    UserRecord record;
    if (!file) return 0;

    while (fread(&record, sizeof record, 1, file) == 1) {
        if (strcmp(record.username, username) == 0) {
            memcpy(salt, record.salt, SALT_LEN);
            memcpy(hash, record.hash, HASH_LEN);
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}
