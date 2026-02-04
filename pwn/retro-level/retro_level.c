#include <stdio.h>
#include <string.h>

void win() {
    char flag[128];
    FILE *fp = fopen("flag.txt", "r");
    if (fp == NULL) {
        printf("Sorry, failed to open the flag file.\n");
        return;
    }
    // Read the flag file content into buffer safely
    if (fread(flag, 1, sizeof(flag), fp) > 0) {
        printf("Congratulations! You've hacked the game and unlocked the secret level!\n");
        puts(flag);
        fflush(stdout);
    } else {
        printf("Flag file is empty.\n");
    }
    fclose(fp);
}

void start_game() {
    char player_name[16];
    printf("Welcome to Retro Invaders!\n");
    printf("Enter your player name: ");
    gets(player_name);
    printf("Greetings, %s! Prepare to defend the planet!\n", player_name);
}

int main() {
    // Set stdout to be unbuffered
    setvbuf(stdout, NULL, _IONBF, 0);
    start_game();
    printf("Good luck...\n");
    return 0;
}
