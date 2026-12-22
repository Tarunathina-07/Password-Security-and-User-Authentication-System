#include <stdio.h>
#include <string.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>
#include "security.h"

extern int create_password_hash(const char *, const unsigned char *,
                                unsigned char *);

static void read_text(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) buffer[0] = '\0';
    buffer[strcspn(buffer, "\n")] = '\0';
}

int register_user(void) {
    char username[USERNAME_LEN], password[128];
    unsigned char salt[SALT_LEN], hash[HASH_LEN];

    read_text("Create username: ", username, sizeof username);
    if (username[0] == '\0') {
        printf("Username cannot be empty.\n");
        return 0;
    }
    if (find_user(username, salt, hash)) {
        printf("Username already exists.\n");
        return 0;
    }
    read_text("Create password (8+ chars, upper/lower/digit/symbol): ",
              password, sizeof password);
    if (!password_is_strong(password)) {
        printf("Password does not meet the strength requirements.\n");
        return 0;
    }
    if (RAND_bytes(salt, SALT_LEN) != 1 ||
        !create_password_hash(password, salt, hash)) {
        printf("Could not generate secure password data.\n");
        return 0;
    }
    if (!save_user(username, salt, hash)) {
        printf("Could not save account.\n");
        return 0;
    }
    log_activity(username, "REGISTER");
    printf("Registration successful.\n");
    OPENSSL_cleanse(password, sizeof password);
    return 1;
}

int login_user(void) {
    char username[USERNAME_LEN], password[128];
    unsigned char salt[SALT_LEN], stored[HASH_LEN], entered[HASH_LEN];

    read_text("Username: ", username, sizeof username);
    read_text("Password: ", password, sizeof password);
    if (!find_user(username, salt, stored) ||
        !create_password_hash(password, salt, entered) ||
        CRYPTO_memcmp(stored, entered, HASH_LEN) != 0) {
        printf("Invalid username or password.\n");
        log_activity(username, "LOGIN_FAILED");
        OPENSSL_cleanse(password, sizeof password);
        return 0;
    }
    printf("Login successful. Welcome, %s!\n", username);
    log_activity(username, "LOGIN_SUCCESS");
    OPENSSL_cleanse(password, sizeof password);
    return 1;
}
