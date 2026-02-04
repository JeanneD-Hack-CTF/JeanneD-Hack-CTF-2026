#include <string.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define PINCODE_PATH                "pincode.txt"
#define PINCODE_LENGTH               10
#define PINCODE_LETTERS              "0123456789"
#define PINCODE_LETTERS_LENGTH       10

#define ERROR_OPENING_PINCODE_FILE -1
#define ERROR_READING_PINCODE_FILE -2
#define ERROR_CLOSING_PINCODE_FILE -3
#define ERROR_WRITING_PINCODE_FILE -4
#define ERROR_GENERATING_PINCODE   -5
#define ERROR_HIDDEN_FLAG          -1337

#define SLOTS_PER_DAY (6 * 24)
#define VERSION_INDEX (SLOTS_PER_DAY)

static const char *passphrase = "LibPasscode, A secure way to verify your PIN!";

// Function for initializing the random number generator using a mix of hardcoded passphrase and time
static void init_random(unsigned int seed) {
    const char *ptr = passphrase;
    unsigned int hash = 0;
    while (*ptr) {
        hash = (hash << 5) + hash + *ptr++;
    }

    // Round the seed to the nearest multiple of 600 (10 minutes)
    seed = seed - (seed % 600); 
    srand(seed ^ hash);
}

// Function for generating a pincode
static int generate_pincode(unsigned char *buffer, size_t length) {
    for (size_t i = 0; i < length; i++) {
        buffer[i] = PINCODE_LETTERS[rand() % PINCODE_LETTERS_LENGTH];
    }
    buffer[length] = '\0';
    return 0;
}

// Helper to get the current slot index (0-143) using arithmetic
static int get_current_slot() {
    time_t now = time(NULL);
    // Convert to minutes since epoch, then get minutes since start of day
    unsigned long minutes_since_epoch = now / 60;
    unsigned long minutes_since_day = minutes_since_epoch % (24 * 60);
    return minutes_since_day / 10;
}

// Helper to read a specific line from pincode.txt using open/read/close
static int read_pincode_line(int index, char *out, size_t outlen) {
    int fd = open(PINCODE_PATH, O_RDONLY);
    if (fd == -1) return -1;
    ssize_t n;
    int current = 0;
    size_t pos = 0;
    char c;
    while ((n = read(fd, &c, 1)) == 1) {
        if (c == '\n' || c == '\r') {
            if (current == index) {
                out[pos] = '\0';
                close(fd);
                return 0;
            }
            pos = 0;
            current++;
            continue;
        }
        if (current == index && pos < outlen - 1) {
            out[pos++] = c;
        }
    }
    if (current == index) {
        out[pos] = '\0';
        close(fd);
        return 0;
    }
    close(fd);
    return -2;
}

// Exported function for arming the bomb
int arm_bomb() {
    unsigned char buffer[PINCODE_LENGTH + 1];
    int fd = open(PINCODE_PATH, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        return ERROR_OPENING_PINCODE_FILE;
    }
    init_random((unsigned int)time(NULL));
    // Generate 144 PINs for each 10min slot
    for (int i = 0; i < SLOTS_PER_DAY; i++) {
        if (generate_pincode(buffer, PINCODE_LENGTH) != 0) {
            close(fd);
            return ERROR_GENERATING_PINCODE;
        }
        if (write(fd, buffer, PINCODE_LENGTH) == -1 || write(fd, "\n", 1) == -1) {
            close(fd);
            return ERROR_WRITING_PINCODE_FILE;
        }
    }
    // Generate version PIN
    if (generate_pincode(buffer, PINCODE_LENGTH) != 0) {
        close(fd);
        return ERROR_GENERATING_PINCODE;
    }
    if (write(fd, buffer, PINCODE_LENGTH) == -1 || write(fd, "\n", 1) == -1) {
        close(fd);
        return ERROR_WRITING_PINCODE_FILE;
    }
    if (close(fd) == -1) {
        return ERROR_CLOSING_PINCODE_FILE;
    }
    return 1;
}

// Exported function for PIN verification
int check_flag(const char* pin) {
    printf("[LibPasscode] Checking PIN: %s\n", pin);
    if (strcmp(pin, "1337") == 0) {
        return ERROR_HIDDEN_FLAG;
    }
    char pincode[PINCODE_LENGTH + 2];
    int slot = get_current_slot();
    if (read_pincode_line(slot, pincode, sizeof(pincode)) != 0) {
        return ERROR_OPENING_PINCODE_FILE;
    }
    if (strcmp(pin, pincode) == 0) {
        return 1;
    }
    return 0;
}

// Exported function for getting error messages
const char *get_error_message(int error_code) {
    static char buf[64];
    if (error_code == ERROR_HIDDEN_FLAG) {
        // Use the version PIN (last line in pincode.txt)
        char version_pin[PINCODE_LENGTH + 2];
        if (read_pincode_line(VERSION_INDEX, version_pin, sizeof(version_pin)) != 0) {
            snprintf(buf, sizeof(buf), "LibPasscode v1.2.3-ERROR");
        } else {
            snprintf(buf, sizeof(buf), "LibPasscode v1.2.3-%s", version_pin);
        }
        return buf;
    }
    switch (error_code) {
        case ERROR_OPENING_PINCODE_FILE:
            return "Error opening pincode file";
        case ERROR_READING_PINCODE_FILE:
            return "Error reading pincode file";
        case ERROR_CLOSING_PINCODE_FILE:
            return "Error closing pincode file";
        case ERROR_WRITING_PINCODE_FILE:
            return "Error writing pincode file";
        case ERROR_GENERATING_PINCODE:
            return "Error generating pincode";
        default:
            return "Unknown error";
    }
}   