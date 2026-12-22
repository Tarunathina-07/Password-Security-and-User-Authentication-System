#ifndef SECURITY_H
#define SECURITY_H

#define USERNAME_LEN 50
#define SALT_LEN 16
#define HASH_LEN 32
#define ITERATIONS 100000
#define USERS_FILE "users.dat"
#define LOG_FILE "activity.log"

int register_user(void);
int login_user(void);
int change_password(void);
int password_is_strong(const char *password);
int save_user(const char *username, const unsigned char *salt,
              const unsigned char *hash);
int find_user(const char *username, unsigned char *salt,
              unsigned char *hash);
void log_activity(const char *username, const char *action);
void clear_input_buffer(void);

#endif
