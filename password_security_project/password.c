#include <ctype.h>
#include <string.h>
#include <openssl/evp.h>
#include "security.h"

int password_is_strong(const char *password) {
    int upper = 0, lower = 0, digit = 0, special = 0;
    size_t i, length = strlen(password);

    if (length < 8) return 0;
    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)password[i];
        if (isupper(ch)) upper = 1;
        else if (islower(ch)) lower = 1;
        else if (isdigit(ch)) digit = 1;
        else special = 1;
    }
    return upper && lower && digit && special;
}

int create_password_hash(const char *password,
                         const unsigned char *salt,
                         unsigned char *hash) {
    return PKCS5_PBKDF2_HMAC(password, (int)strlen(password),
        salt, SALT_LEN, ITERATIONS, EVP_sha256(), HASH_LEN, hash);
}
