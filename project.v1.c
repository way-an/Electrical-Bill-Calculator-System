#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//To getTime
#include <time.h>
//To use getch for passwordMask
#include <conio.h>
//To check CMD window size
#include <windows.h> 

//Colour code macros ; use prtCentBackspc("STRING", -6)
#define COLOR_RED "\e[91m"
#define COLOR_YELLOW "\e[38;5;226m"   //use -9 instead
#define COLOR_YELLOW_SOFT "\e[38;5;229m"
#define COLOR_BLUE "\e[94m"
#define COLOR_CYAN "\e[38;5;123m"
#define COLOR_PURPLE "\e[38;5;213m"
#define COLOR_LIME "\e[38;5;118m"
#define COLOR_PINK "\e[38;5;211m"
#define COLOR_GREEN_LIGHT "\e[38;2;191;255;2m"
#define COLOR_RESET "\e[0m"


//Structs
typedef struct {
    int height;
    int width;
}winSize;

//Function prototypes
int startMenu ();
int loginMenu ();
int registerMenu ();

int userMenu ();
int calculator (); 
int accountDetails ();     // <--
int helpSection ();        // <--
int printing_receipt (char fullname[], char username[]); 

int check_alpha (char fullname[]);
int check_digit (char Username[]);
int check_alpha_digit (char Username[]);
void check_input_spacing (char *spc);

void fgetStr (char *handledStr, int n);
void prtCent (char* inputStr);
void prtCentBackspc (char* inputStr, int bkspc);
int passwordMask (char *password);
void get_time (FILE *target); 
winSize getWindowSize ();
void titleHeader ();
void exitApp ();
int register_data (char fullname[], char username[], char password[]); 
int get_data (char *username, char *password, char name[]);


//#********************* MAIN *********************#
int main () {
    exitApp();
    int startMenu_select = 0, userMenu_select = 0;

    startMenu_select = startMenu();

    do {
        if (startMenu_select == 1) {
            userMenu_select = loginMenu();
            do {
                if (userMenu_select == 5) {
                    userMenu_select = userMenu();
                }
                else if (userMenu_select == 1) {
                    userMenu_select = accountDetails();
                }
                else if (userMenu_select == 2) {
                    userMenu_select = calculator();
                }
                else if (userMenu_select == 3) {
                    userMenu_select = helpSection();
                }
                else if (userMenu_select == 0) 
                    userMenu_select = loginMenu();    // default non-destructive case
                else if (userMenu_select == 0){
                    startMenu_select = 0;
                    break;
                }
            }while (userMenu_select != 4);
        }
        else if (startMenu_select == 2) {           
            startMenu_select = registerMenu();   // default non-destructive case
        }
        else if (startMenu_select == 0) {
            startMenu_select = startMenu();
        }
        else {
            printf("\n\nSomething went wrong fix it pls...");
            break;
        }
    }while (startMenu_select != 3);

    system("pause");
    exitApp();
    return 0;
}


//#----------------COMPONENT MAIN FUNCTIONS-------------#//

int startMenu() {
    titleHeader();

    char choice[3] = "0";

    printf(COLOR_PURPLE);
    prtCent("Do you want to:");
    printf(COLOR_RESET);
    printf("\n");
    prtCentBackspc("1. " COLOR_YELLOW_SOFT "Login\n" COLOR_RESET, -4);
    prtCentBackspc("2. " COLOR_YELLOW_SOFT "Register\n" COLOR_RESET, -6);
    prtCentBackspc("3. " COLOR_YELLOW_SOFT "Exit\n" COLOR_RESET, -4);

    printf("\n\n");
    prtCentBackspc(COLOR_CYAN "Enter your choice: " COLOR_RESET, 8);
    fgetStr(choice, 3);
    
    if ((!strcmp(choice, "1") || !strcmp(choice, "2") || !strcmp(choice, "3"))) 
        return atoi(choice);
    
    printf("\n\n\n" COLOR_RED);
    prtCent("Invalid selection. Please try again.");
    printf(COLOR_RESET "\n");
    prtCentBackspc("", 23);
    _getch();

    return 0;
}


int registerMenu () {  
    titleHeader();

    char fullname[90], username[30], password[30], cfmPassword[30];

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# =========== " COLOR_YELLOW "REGISTER" COLOR_RESET " ============ #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    prtCentBackspc("Enter your full name : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(fullname, 90);
    printf(COLOR_RESET);

    prtCentBackspc("Enter your username  : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(username, 30);
    printf(COLOR_RESET);
    if (!check_alpha_digit(fullname)) {
        printf("\n\n\n" COLOR_RED);
        prtCent("Username invalid. Please try again.");
        printf(COLOR_RESET "\n\n\n");
        prtCentBackspc("", 23);
        _getch();
        return 2;
    }
    
    prtCentBackspc("Enter your password  : ", 11);
    printf(COLOR_YELLOW_SOFT);
    passwordMask(password);
    printf(COLOR_RESET);
    prtCentBackspc("Confirm your password: ", 11);
    printf(COLOR_YELLOW_SOFT);
    passwordMask(cfmPassword);
    printf(COLOR_RESET);

    if (!strcmp(password, cfmPassword)) {
        printf("\n\n\n");
        printf(COLOR_LIME);
        prtCent("Registration successful!");
        printf(COLOR_RESET);
        prtCentBackspc("", 23);
        _getch();
        return 0;
    }

    printf("\n\n\n" COLOR_RED);
    prtCent("Passwords do not match. Please try again.");
    printf(COLOR_RESET "\n\n\n");
    prtCentBackspc("", 23);
    _getch();
    return 2;
}


int loginMenu () {
    titleHeader();

    char username[30], password[30];

    prtCent("-----------------------------------------");

    prtCentBackspc("<(# ============= " COLOR_YELLOW "LOGIN" COLOR_RESET " ============= #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    printf(COLOR_CYAN);
    prtCentBackspc("Enter username : ", 14);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(username, 30);

    printf(COLOR_CYAN);
    prtCentBackspc("Enter password : ", 14);
    printf(COLOR_YELLOW_SOFT);
    passwordMask(password);
    printf(COLOR_RESET);

    if (!strcmp(password, "eugene")) {   //password check
        printf("\n\n\n");
        printf(COLOR_LIME);
        prtCent("Login successful!");
        printf(COLOR_RESET);
        prtCentBackspc("", 23);     //spacing for cursor placement when paused
        _getch();
        return 5;
    } 

    printf("\n\n\n" COLOR_RED);
    prtCent("Username or password is invalid.");
    printf(COLOR_RESET "\n\n\n");
    prtCentBackspc("", 23);
    _getch();
    
    return 0; 
}


int userMenu () {
    titleHeader();

    char choice[3] = "0";

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# =========== " COLOR_YELLOW "USER MENU" COLOR_RESET " =========== #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    printf(COLOR_PURPLE);
    prtCent("Enter selection:");
    printf(COLOR_RESET);
    prtCentBackspc("1. " COLOR_YELLOW_SOFT "User Details\n" COLOR_RESET, -2);
    prtCentBackspc("2. " COLOR_YELLOW_SOFT "Calculate Electric Bill\n" COLOR_RESET, -7);
    prtCentBackspc("3. " COLOR_YELLOW_SOFT "Help\n" COLOR_RESET, 2);
    prtCentBackspc("4. " COLOR_YELLOW_SOFT "Exit\n" COLOR_RESET, 2);

    printf("\n\n" COLOR_CYAN);
    prtCentBackspc("Enter your choice: ", 12);
    printf(COLOR_RESET);
    fgetStr(choice, 3);

    if ((!strcmp(choice, "1") || !strcmp(choice, "2") || !strcmp(choice, "3") || !strcmp(choice, "4"))) 
        return atoi(choice);

    printf("\n\n\n" COLOR_RED);
    prtCent("Invalid selection. Please try again.");
    printf(COLOR_RESET"\n");
    prtCentBackspc("", 23);
    _getch();
    return 5;
}


int calculator () {
    titleHeader();

    char kilowatt[10] = "0";

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# ==== " COLOR_YELLOW "CALCULATE ELECTRIC BILL" COLOR_RESET " ==== #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    prtCentBackspc(COLOR_CYAN "Enter your usage in killowatt-hours (kWh): " COLOR_YELLOW_SOFT, 5);
    fgetStr(kilowatt, 10);
    printf(COLOR_RESET);
    if (!check_digit(kilowatt)) {
        printf("\n\n\n" COLOR_RED);
        prtCent("Value is invalid. Please try again.");
        printf(COLOR_RESET "\n");
        _getch();
        return 2;
    }

    printf("\n\n");
    return 5;
}


int accountDetails ()
{
    titleHeader(); 

    prtCent("-----------------------------------------------");
    prtCentBackspc("<(# ============ " COLOR_YELLOW "ACCOUNT DETAILS" COLOR_RESET " ============ #)>\n", -8);
    prtCent("-----------------------------------------------");
    printf("\n\n");

    
    prtCentBackspc(COLOR_GREEN_LIGHT "Name  \t: \n" COLOR_RESET, 9); // RMB to put name 
    prtCentBackspc(COLOR_GREEN_LIGHT "Username  \t: \n" COLOR_RESET, 7);
    prtCentBackspc(COLOR_GREEN_LIGHT "Phone number : \n" COLOR_RESET, 6);
    prtCentBackspc(COLOR_GREEN_LIGHT "Address \t: \n" COLOR_RESET, 8);
    prtCentBackspc(COLOR_GREEN_LIGHT "Address 2  \t: \n\n" COLOR_RESET, 6);

    _getch();

    return 5; 
}


int helpSection () {
    titleHeader();

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# =========== " COLOR_YELLOW "HELP DESK" COLOR_RESET " =========== #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    prtCentBackspc("For assistance, please contact: \n" COLOR_RESET, -4);
    prtCent("-----------------------------------------------\n");
    prtCentBackspc(COLOR_YELLOW_SOFT "Mr Lauh Eugene: " COLOR_PURPLE "+60 11-27605244\n" COLOR_RESET, -5);
    prtCentBackspc(COLOR_PURPLE "251021944@studentmail.unimap.edu.my" COLOR_RESET, -17);

    prtCentBackspc("", 23);
    _getch();
    printf("\n\n");
    return 5;
}


int printing_receipt (char name[], char user[]) {
    int margin = 21; 
    int margin1 = 11; 

    FILE *pFile = fopen("Bill Receipt.txt", "w");

    if (pFile == NULL){
        printf("File cannot be open.");
        return 1; 
    }

    fprintf(pFile, "\n\n");
    fprintf(pFile, "%*s%s\n", margin, " ", "-------------------------------------");
    fprintf(pFile, "%*s%s\n", margin, " ", "| UniMap's Electric Bill Calculator |");
    fprintf(pFile, "%*s%s\n", margin, " ", "|        BUMITA B-L4-1 Fridge       |");
    fprintf(pFile, "%*s%s\n", margin, " ", "-------------------------------------");
    fprintf(pFile, "\n");

    fprintf(pFile, "%*s%s\n\n", margin1, " ", "=========================================================");

    fprintf(pFile, "%*s%s%s\n", margin1, " ", "Name \t:  ", name); // RMB to change the array 
    fprintf(pFile, "%*s%s%s\n", margin1," ", "Username \t:  ", user);

    get_time (pFile);

    fclose(pFile);

    return 0;
}





//#----------------VALIDATION FUNCTIONS-------------#//

int check_alpha (char Name[]) {
    for (int i = 0; Name[i] != '\0'; i++){
        if (!isalpha(Name[i]) && !isspace(Name[i]) && !ispunct(Name[i]))
            return 0;
    }
    return 1; 
}


int check_digit (char Num[]) {
    for (int i = 0; Num[i] != '\0'; i++){
        if(!isdigit(Num[i]))
            return 0; 
    }
    return 1; 
}

int check_alpha_digit (char Username[]) {
    for (int i = 0; Username[i] != '\0'; i++){
        if(!isalnum(Username[i]) && !isspace(Username[i]))
            return 0; 
    }
    return 1; 
}

void check_input_spacing (char *spc) {
    int index = 0, i = 0; 

    while (spc[index] == ' ' || spc[index] == '\t' || spc[index] == '\n')
        index ++; 

    if (index == 0) 
        return; 
    
    while (spc[index] != '\0'){
        spc[i] = spc[index]; 
        i ++;
        index ++; 
    }
    spc[i] = '\0'; 

    return;
}





//#----------------UTILITY FUNCTIONS-------------#//

void fgetStr (char* handledStr, int n) {
    char tempStr[100]= "0";     // Hence max length of str is 100 in whole program
    fgets(tempStr, 100, stdin); 

    //Flush residue extra input in buffer
    if (strchr(tempStr, '\n') == NULL && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }

    tempStr[strcspn(tempStr, "\n")] = 0;
    check_input_spacing(tempStr);

    strncpy(handledStr, tempStr, n-1);  
    handledStr[n-1] = '\0';

    return;
}

void prtCent (char* inputStr) {
    winSize size = getWindowSize();
    int spacing = (size.width - strlen(inputStr))/2;
    if (spacing < 0) spacing = 0;
    printf("%*s%s\n", spacing, "", inputStr);

    return;
}

void prtCentBackspc (char* inputStr, int bkspc) {
    winSize size = getWindowSize();
    int spacing = (size.width - strlen(inputStr))/2 - bkspc;
    if (spacing < 0) spacing = 0;
    printf("%*s%s", spacing, "", inputStr);     //note: LACKING \n NEWLINE


    return;
}

int passwordMask (char *password) {
    int i = 0, c = 0;
    while (i <= 30)
    {
        password[i] = (char) getch();
        c = password[i];
        if(c == 13) 
            break;
        else if(c == 8) // Backspace
        {
            if (i > 0) { // Don't backspace if at the start
                i--;
                printf("\b \b"); // Move back, print a space to "erase", move back again
            }
            continue;
        }
        printf("*");
            i++;
    }
    password[i] = '\0';
    printf("\n");
    return 0;
}

void get_time (FILE *target) {
    time_t now = time(NULL); 
    struct tm *current_time = localtime(&now);

    fprintf(target,"%11sDate \t:  %d/%d/%d"," ", current_time -> tm_mday, current_time -> tm_mon + 1, current_time -> tm_year + 1900);

    return;
}


winSize getWindowSize () {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    winSize size;

    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    size.width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    size.height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    return size;
}

void titleHeader () {

    time_t night = time(NULL); 
    struct tm *nightmode = localtime(&night); 
    
    system("cls");
    
    printf("\n\n");
    
    if (nightmode -> tm_hour >= 0 && nightmode -> tm_hour <= 4)
        prtCentBackspc(COLOR_GREEN_LIGHT "[ NIGHT MODE: ACTIVE ]\n\n" COLOR_RESET, -13);

    
    prtCent("-----------------------------------------------");
    prtCentBackspc("|      " COLOR_BLUE "UniMap's Electric Bill Calculator" COLOR_RESET "      |\n", -5);
    prtCentBackspc("|             " COLOR_BLUE "BUMITA B-L4-1 Fridge" COLOR_RESET "            |\n", -5);
    prtCent("-----------------------------------------------");
    printf("\n\n");

    return;
}

void exitApp () {
    printf("\033[0m");  //reset text colour
    printf("\n\n\n");
    return;
}

int register_data (char fullname[], char username[], char password[])
{
    FILE *accFile = fopen ("Account Data.txt", "a"); 

    if (accFile == NULL){
        printf("File cannot be open"); 
        return 1; 
    }

    fprintf(accFile, "%s\n", fullname);
    fprintf(accFile, "%s\n", username);
    fprintf(accFile, "%s\n", password);

    fclose(accFile); 

    return 1;
}

int get_data (char *username, char *password, char name[])
{   
    char storeName[100];
    char storeUser[100]; 
    char storePass[100]; 
    int login = 0; 

    FILE *dataFile = fopen ("Account Data.txt", "r");

    if (!dataFile)
        return 0; 

    while (fgets(storeName, sizeof(storeName), dataFile)){
        fgets(storeUser, sizeof(storeUser), dataFile); 
        fgets(storePass, sizeof(storePass), dataFile); 

        storeName[strcspn(storeName, "\n")] = '\0'; 
        storeUser[strcspn(storeUser, "\n")] = '\0'; 
        storePass[strcspn(storePass, "\n")] = '\0'; 

        if (strcmp(username, storeUser) == 0 && strcmp(password, storePass) == 0){
            login = 1; 
            break; 
        }
    }
    fclose(dataFile); 
    strcpy(name, storeName);
    return login; 
}


/***
 * 29TH DEC 2025 DAY 1
 * DONE UTILITIES --> centered printf func & manual backspaced ver, UI main header func, coloured text
 * DONE UI --> startMenu, loginMenu, registerMenu, userMenu
 * XXX PENDING --> fgets input for all menus, import validation funcs, txt receipt
 * 
 * 30TH DEC 2025 DAY 2
 * Wrote main() algorithm
 * MODIFIED UTILITIES --> Fixed prtCent formula.
 * DONE UI --> calculator, HALF OF helpSection
 * XXX PENDING --> gets input for all menus, import validation funcs, txt receipt, getTime, implement passwordMask
***/