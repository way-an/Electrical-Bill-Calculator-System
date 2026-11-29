#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#define TOXIC_LIME "\033[38;2;191;255;2m"
#define RESET      "\033[0m"
#define CYAN       "\033[36m"
#define WHITE      "\033[97m"

void launch_firework() {
    // 1. THE ROCKET ASCENT
    for (int i = 0; i < 5; i++) {
        system("cls");
        for (int s = 0; s < (6 - i); s++) printf("\n");
        printf("\t\t\t\t      " WHITE "^\n");
        printf("\t\t\t\t      |\n");
        Sleep(150);
    }

    // 2. THE MEGA EXPLOSION
    system("cls");
    printf("\n\n\n\n");
    printf("\t\t\t" TOXIC_LIME "      .     '     .      \n");
    printf("\t\t\t" TOXIC_LIME "    .      .  |  .      .    \n");
    printf("\t\t\t" TOXIC_LIME "       '  \\   |   /  '       \n");
    printf("\t\t\t" TOXIC_LIME "     ---  -- " WHITE "2026" TOXIC_LIME " --  ---    \n");
    printf("\t\t\t" TOXIC_LIME "       .  /   |   \\  .       \n");
    printf("\t\t\t" TOXIC_LIME "    .      .  |  .      .    \n");
    printf("\t\t\t" TOXIC_LIME "      '     .     '      \n" RESET);
    
    Beep(800, 300);
    Sleep(500);
}

int main() {
    struct tm *t;
    time_t now;

    SetConsoleTitle("FINAL COUNTDOWN - UNI PROJECT 2026");

    while (1) {
        now = time(NULL);
        t = localtime(&now);

        // TRIGGER: Midnight hits! (Year switches to 2026 / 126)
        if (t->tm_year >= 126) {
            break;
        }

        // Calculations
        int h = 23 - t->tm_hour;
        int m = 59 - t->tm_min;
        int s = 59 - t->tm_sec;

        system("cls");
        printf(TOXIC_LIME "\n\n\t\t[ HOSTEL SURVIVAL: COUNTDOWN TO 2026 ]" RESET);
        printf("\n\t\t---------------------------------------");
        printf("\n\t\t CURRENT TIME: %02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
        printf("\n\t\t---------------------------------------");
        printf("\n\t\t TIME REMAINING:");
        printf("\n\t\t      " TOXIC_LIME "%02dh : %02dm : %02ds" RESET, h, m, s);
        printf("\n\t\t---------------------------------------");
        printf("\n\t\t Press 't' to test the firework early!");

        // Manual Test Trigger
        if (_kbhit()) {
            if (_getch() == 't') break;
        }

        Sleep(1000);
    }

    // THE FINALE
    for(int i = 0; i < 3; i++) {
        launch_firework();
    }

    system("cls");
    printf("\n\n\n\t\t" TOXIC_LIME "====================================\n");
    printf("\t\t      HAPPY NEW YEAR 2026!      \n");
    printf("\t\t====================================\n" RESET);
    printf("\t\t  You stay in hostel, you code,\n");
    printf("\t\t  You level up. Respect, bro.\n\n");
    
    Beep(523, 200); Beep(659, 200); Beep(783, 200); Beep(1046, 400);

    printf("\t\t Press any key to finish the mission...");
    _getch();

    return 0; // Return 0 = Success!
}