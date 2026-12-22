#include <stdio.h>
#include <string.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>
#include "security.h"

extern int create_password_hash(const char *, const unsigned char *,
                                unsigned char *);

int change_password(void) {
    char username[USERNAME_LEN], old_password[128], new_password[128];
    unsigned char salt[SALT_LEN], stored[HASH_LEN], entered[HASH_LEN];
    unsigned char new_salt[SALT_LEN], new_hash[HASH_LEN];

    printf("Username: ");
    if (!fgets(username, sizeof username, stdin)) return 0;
    username[strcspn(username, "\n")] = '\0';

    printf("Current password: ");
    if (!fgets(old_password, sizeof old_password, stdin)) return 0;
    old_password[strcspn(old_password, "\n")] = '\0';

    if (!find_user(username, salt, stored) ||
        !create_password_hash(old_password, salt, entered) ||
        CRYPTO_memcmp(stored, entered, HASH_LEN) != 0) {
        printf("Account verification failed.\n");
        OPENSSL_cleanse(old_password, sizeof old_password);
        return 0;
    }

    printf("New password: ");
    if (!fgets(new_password, sizeof new_password, stdin)) return 0;
    new_password[strcspn(new_password, "\n")] = '\0';

    if (!password_is_strong(new_password)) {
        printf("Choose a stronger password.\n");
        OPENSSL_cleanse(old_password, sizeof old_password);
        OPENSSL_cleanse(new_password, sizeof new_password);
        return 0;
    }

    /* This academic prototype appends a replacement record.
       find_user reads the first match, so a production system should
       rewrite the data store atomically instead. */
    if (RAND_bytes(new_salt, SALT_LEN) != 1 ||
        !create_password_hash(new_password, new_salt, new_hash)) {
        printf("Could not update password.\n");
        return 0;
    }
    printf("Password change prepared, but persistent replacement is not "
           "enabled in this prototype.\n");
    log_activity(username, "PASSWORD_CHANGE_REQUESTED");
    OPENSSL_cleanse(old_password, sizeof old_password);
    OPENSSL_cleanse(new_password, sizeof new_password);
    return 1;
}
