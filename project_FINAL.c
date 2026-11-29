#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
//To use toupper()
#include <ctype.h>
//To getTime
#include <time.h>
//To use getch() for passwordMask / system pause
#include <conio.h>
//To check CMD window size
#include <windows.h> 

//Colour code macros ; use prtCentBackspc()
#define COLOR_RED "\033[91m"
#define COLOR_YELLOW "\033[38;5;226m"
#define COLOR_YELLOW_SOFT "\033[38;5;229m"
#define COLOR_BLUE "\033[94m"
#define COLOR_CYAN "\033[38;5;123m"
#define COLOR_PURPLE "\033[38;5;213m"
#define COLOR_ORANGE "\033[38;5;222m"
#define COLOR_INDIGO "\033[38;5;75m"
#define COLOR_LIME "\033[38;5;118m"
#define COLOR_CYAN_LIGHT "\033[38;5;195m"
#define COLOR_GREEN_LIGHT "\033[38;2;191;255;2m"
#define COLOR_RESET "\033[0m"


//Structs
typedef struct {    //Struct type purely for getting windows size
    int height;
    int width;
} winSize;

struct detail {
    char username[30];
    char fullname[90];
    char password[30];
	char phonenum[30];
	char email[30];
};

//Structs for time
time_t now; 
struct tm *current_time;

//Enumerations
typedef enum {
	MENU_START,
	MENU_LOGIN,
	MENU_REGISTER,
	MENU_USER,
	
	ACCOUNT_DETAILS,
    UPDATE_DETAILS,
	CALCULATOR,
	HELP_SECTION,

	EXITAPP
} menuState;

//Global variables
struct detail userDetail = {"0", "0", "0", "0", "0"};

//Main component functions
menuState startMenu ();
menuState loginMenu ();
menuState registerMenu ();

menuState userMenu ();
menuState accountDetails ();
menuState updateDetails ();
menuState calculator (); 
menuState helpSection ();

//Partial output functions
void titleHeader ();
int printing_receipt (char fullname[], char username[], float total_amount, float usage, float sst, float amt); 
void dsp_receipt (char fullname[], char username[], float total_amount, float usage, float sst, float amt);

//Validation 
int check_alpha (char fullname[]);
int check_digit (char Username[]);  
int check_alpha_digit (char Username[]);
int check_phonenumFmt (char str[]);
int check_emailFmt(char str[]);
void check_input_spacing (char *spc);

//Authentication 
int register_user (char fullname[], char username[], char phoneNum[], char email[], char password[]);
int edit_user (char username[], char fullname[], char password[], char phonenum[], char email[]);
int auth_user (char *username, char *password);

//Utility Functions
void get_time ();
winSize getWindowSize ();
float calculate_amount (float usage);
void fgetStr (char* handledStr, int n);
void prtCent (char* inputStr);
void prtCentBackspc (char* inputStr, int bkspc);
int passwordMask (char *password);
void exitApp ();



//#********************* MAIN *********************#

int main () {
    menuState selector = MENU_START;

	do{
		switch (selector) {
			case MENU_START:
				selector = startMenu();
			break;
			case MENU_USER:
				selector = userMenu();
			break;
			case ACCOUNT_DETAILS:
				selector = accountDetails();
			break;
            case UPDATE_DETAILS:
                selector = updateDetails();
            break;
			case CALCULATOR:
				selector = calculator();
			break;
			case HELP_SECTION:
				selector = helpSection();
			break;
			case MENU_LOGIN:
				selector = loginMenu();
			break;
			case MENU_REGISTER:
				selector = registerMenu();
			break;
			default:
				printf("\n\nSomething went wrong fix it pls...");    //Unlikely fallback error case
                _getch();
				selector = MENU_START; 
				break;
    	}
	} while (selector != EXITAPP);

	exitApp();
    return 0;
}



//#----------------COMPONENT MAIN FUNCTIONS-------------#//

menuState startMenu() {
    titleHeader();

    char choice[3] = "0";

    printf(COLOR_PURPLE);
    prtCent("Do you want to:");
    printf(COLOR_RESET);
    printf("\n");
    prtCentBackspc(" 1. " COLOR_YELLOW_SOFT "Login\n" COLOR_RESET, -4);
    prtCentBackspc("2. " COLOR_YELLOW_SOFT "Register\n" COLOR_RESET, -6);
    prtCentBackspc("3. " COLOR_YELLOW_SOFT "Exit\n" COLOR_RESET, -4);

    printf("\n\n");
    prtCentBackspc(COLOR_CYAN "Enter your choice: " COLOR_RESET, 7);
    fgetStr(choice, 3);
    
	//Menu select
	if (!strcmp(choice, "1")) {
		return MENU_LOGIN;
	}
	else if (!strcmp(choice, "2")) {
		return MENU_REGISTER;
	}
	else if (!strcmp(choice, "3")) {
		return EXITAPP;
	}

    printf("\n\n\n" COLOR_RED);
    prtCent("Invalid selection. Please try again.");
    printf(COLOR_RESET "\n");
    prtCentBackspc("", 23);
    _getch();

    return MENU_START;
}


menuState loginMenu () {
    char username[30], password[30];
    for (int i = 0; i < 5; i++) {
        titleHeader();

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

        if (auth_user(username, password)) {   //password check
            printf("\n\n\n");
            printf(COLOR_LIME);
            prtCent("Login successful!");
            printf(COLOR_RESET);
            prtCentBackspc("", 23);     //spacing for cursor placement when paused
            _getch();
            return MENU_USER;
        }
        printf("\n\n\n" COLOR_RED);
        prtCent("Username or password is invalid.");
        printf(COLOR_RESET "\n");
        prtCentBackspc("", 23);
        _getch();
    }

    printf(COLOR_RED"\n\n");
    prtCent("Access denied.");
    printf(COLOR_PURPLE);
    prtCent("Returning to main menu");
    printf(COLOR_RESET "\n");
    prtCentBackspc("", 23);
    _getch();
    return MENU_START; 
}


menuState registerMenu () {  
    titleHeader();

    char username[30], fullname[90], phonenum[30], email[30], password[30], cfmPassword[30];

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# =========== " COLOR_YELLOW "REGISTER" COLOR_RESET " ============ #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    prtCentBackspc("Enter your username  : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(username, 30);
    printf(COLOR_RESET);
    if (!check_alpha_digit(username) || strlen(username) == 0) {     //Check for invalid username
        printf("\n\n\n" COLOR_RED);
        prtCent("Username invalid. Please try again.");
        printf(COLOR_RESET "\n\n\n");
        prtCentBackspc("", 23);
        _getch();
        return MENU_REGISTER;
    }

    prtCentBackspc("Enter your full name : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(fullname, 90);
    printf(COLOR_RESET);
    if (strlen(fullname) == 0) {     //Check for invalid username
        printf("\n\n\n" COLOR_RED);
        prtCent("fullname invalid. Please try again.");
        printf(COLOR_RESET "\n\n\n");
        prtCentBackspc("", 23);
        _getch();
        return MENU_REGISTER;
    }

	prtCentBackspc("Enter your phone no. : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(phonenum, 30);
    printf(COLOR_RESET);
    if (check_phonenumFmt(phonenum) || strlen(phonenum) == 0) {     //Check for invalid phone num
        printf("\n\n\n" COLOR_RED);
        prtCent("Phone number is invalid. Please try again.");
        printf(COLOR_RESET "\n\n\n");
        prtCentBackspc("", 23);
        _getch();
        return MENU_REGISTER;
    }

	prtCentBackspc("Enter your email     : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(email, 30);
    printf(COLOR_RESET);
    if(check_emailFmt(email) == 0 || strlen(email) == 0){      //Check for invalid email format 
        printf("\n\n\n" COLOR_RED);
        prtCent("Email entered is invalid. Please try again.");
        printf(COLOR_RESET "\n\n\n");
        prtCentBackspc("", 23);
        _getch();

        return MENU_REGISTER;
    }
    
    prtCentBackspc("Enter your password  : ", 11);
    printf(COLOR_YELLOW_SOFT);
    passwordMask(password);
    printf(COLOR_RESET);
    prtCentBackspc("Confirm your password: ", 11);
    printf(COLOR_YELLOW_SOFT);
    passwordMask(cfmPassword);
    printf(COLOR_RESET);

    if (!strcmp(password, cfmPassword) && strlen(password) != 0 && strlen(cfmPassword) != 0) {   //Final password confirmation
        if (register_user(username, fullname, password, phonenum, email)) {
            printf("\n\n\n");
            printf(COLOR_LIME);
            prtCent("Registration successful!");
            printf(COLOR_RESET);
            prtCentBackspc("", 23);
            _getch();
            return MENU_START;
        }
        printf("\n\n\n");
        printf(COLOR_RED);
        prtCent("User is already registered!");
        printf(COLOR_RESET);
        prtCentBackspc("", 23);
        _getch();
        return MENU_START;
    }

    printf("\n\n\n" COLOR_RED);
    prtCent("Passwords do not match. Please try again.");
    printf(COLOR_RESET "\n\n\n");
    prtCentBackspc("", 23);
    _getch();
    return MENU_REGISTER;
}


menuState userMenu () {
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
    prtCentBackspc(" 2. " COLOR_YELLOW_SOFT "Calculate Electric Bill\n" COLOR_RESET, -7);
    prtCentBackspc("3. " COLOR_YELLOW_SOFT "Help\n" COLOR_RESET, 2);
    prtCentBackspc("4. " COLOR_YELLOW_SOFT "Exit\n" COLOR_RESET, 2);

    printf("\n\n" COLOR_CYAN);
    prtCentBackspc("Enter your choice: ", 12);
    printf(COLOR_RESET);
    fgetStr(choice, 3);

	//Menu select
	if (!strcmp(choice, "1")) {
		return ACCOUNT_DETAILS;
	}
	else if (!strcmp(choice, "2")) {
		return CALCULATOR;
	}
	else if (!strcmp(choice, "3")) {
		return HELP_SECTION;
	}
	else if (!strcmp(choice, "4")) {
		return MENU_START;
	}

    printf("\n\n\n" COLOR_RED);
    prtCent("Invalid selection. Please try again.");
    printf(COLOR_RESET"\n");
    prtCentBackspc("", 23);
    _getch();
    return MENU_USER;
}


menuState accountDetails () {
    titleHeader(); 

    char choice[3] = "0";

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# ======== " COLOR_YELLOW "ACCOUNT DETAILS" COLOR_RESET " ======== #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    prtCentBackspc(COLOR_GREEN_LIGHT "Username     : " COLOR_RESET, 1);
    printf(COLOR_YELLOW_SOFT "%s\n", userDetail.username );

	prtCentBackspc(COLOR_GREEN_LIGHT "Name         : " COLOR_RESET, 1); // RMB to put name 
    printf(COLOR_YELLOW_SOFT "%s\n", userDetail.fullname);

    prtCentBackspc(COLOR_GREEN_LIGHT "Phone Number : " COLOR_RESET, 1);
    printf(COLOR_YELLOW_SOFT "%s\n", userDetail.phonenum);

    prtCentBackspc(COLOR_GREEN_LIGHT "Email        : " COLOR_RESET, 1);
    printf(COLOR_YELLOW_SOFT "%s\n", userDetail.email);

	prtCentBackspc(COLOR_GREEN_LIGHT "Password     : " COLOR_RESET, 1);
    printf(COLOR_YELLOW_SOFT);
    for (int i = 0; i < (int) strlen(userDetail.password); i++) printf("*");
    printf(COLOR_RESET"\n\n");

    prtCentBackspc(COLOR_PURPLE"Update your info?\n" COLOR_RESET, -8);
    prtCentBackspc(COLOR_CYAN_LIGHT "1. Yes\n" COLOR_RESET, -7);
    prtCentBackspc(COLOR_CYAN_LIGHT " 2. No\n\n" COLOR_RESET, -7);
    prtCentBackspc(COLOR_CYAN " Enter your choice: " COLOR_RESET, 2);
    fgetStr(choice, 3);
	if (!strcmp(choice, "1")) {
		return UPDATE_DETAILS;
	}
	else if (!strcmp(choice, "2")) {
		return MENU_USER;
	}

    printf("\n\n\n" COLOR_RED);
    prtCent("Invalid selection. Please try again.");
    printf(COLOR_RESET "\n");
    prtCentBackspc("", 23);
    _getch();
    return ACCOUNT_DETAILS;
}


menuState updateDetails () { 
    titleHeader();

    char username[30], fullname[90], phonenum[30], email[30], password[30], cfmPassword[30];
    strcpy(username, userDetail.username);

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# ======== " COLOR_YELLOW "UPDATE DETAILS" COLOR_RESET " ========= #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    prtCentBackspc("Enter your username  : ", 11);
    printf(COLOR_YELLOW_SOFT);
    printf("%s", userDetail.username);    //directly display username
    printf(COLOR_RESET "\n");

    prtCentBackspc("Enter your full name : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(fullname, 30);
    printf(COLOR_RESET);

	prtCentBackspc("Enter your phone no. : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(phonenum, 30);
    printf(COLOR_RESET);
    if (check_phonenumFmt(phonenum)) {     
        printf("\n\n\n" COLOR_RED);
        prtCent("Phone number is invalid. Please try again.");
        printf(COLOR_RESET "\n\n\n");
        prtCentBackspc("", 23);
        _getch();
        return UPDATE_DETAILS;  
    }

	prtCentBackspc("Enter your email     : ", 11);
    printf(COLOR_YELLOW_SOFT);
    fgetStr(email, 30);
    printf(COLOR_RESET);
    if(check_emailFmt(email) == 0){
        printf("\n\n\n" COLOR_RED);
        prtCent("Email entered is invalid. Please try again.");
        printf(COLOR_RESET "\n\n\n");
        prtCentBackspc("", 23);
        _getch();
        return UPDATE_DETAILS;  
    }
    
    prtCentBackspc("Enter your password  : ", 11);
    printf(COLOR_YELLOW_SOFT);
    passwordMask(password);
    printf(COLOR_RESET);
    prtCentBackspc("Confirm your password: ", 11);
    printf(COLOR_YELLOW_SOFT);
    passwordMask(cfmPassword);
    printf(COLOR_RESET);

    if (!strcmp(password, cfmPassword)) {   //Final password confirmation
        if (edit_user(username, fullname, password, phonenum, email)) {
            printf("\n\n\n");
            printf(COLOR_LIME);
            prtCent("Successfully updated info!");
            printf(COLOR_RESET);
            prtCentBackspc("", 23);
            _getch();
            return MENU_USER;
        }
        //UNLIKELY FALLBACK ERROR
        printf("\n\n\n");
        printf(COLOR_RED);
        prtCent("User not found. Please register!");
        printf(COLOR_RESET);
        prtCentBackspc("", 23);
        _getch();
        return MENU_START;
    }

    printf("\n\n\n" COLOR_RED);
    prtCent("Passwords do not match. Please try again.");
    printf(COLOR_RESET "\n\n\n");
    prtCentBackspc("", 23);
    _getch();
    return UPDATE_DETAILS;
}


menuState calculator () {
    titleHeader();

    float amt, sst, total_amount; 
    char kilowatt[10] = "0";
    char cont[3] = "0";

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# ==== " COLOR_YELLOW "CALCULATE ELECTRIC BILL" COLOR_RESET " ==== #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    prtCent("-------------------------------");
    prtCentBackspc("| "COLOR_CYAN "Usage" COLOR_RESET" (" COLOR_PURPLE "kWh" COLOR_RESET ")  |  " COLOR_CYAN "Rate" COLOR_RESET " (" COLOR_PURPLE "cent" COLOR_RESET") |\n", -30);
    prtCent("-------------------------------");
    prtCentBackspc("|   " COLOR_ORANGE "1" COLOR_RESET "  - " COLOR_ORANGE "200" COLOR_RESET "   |     " COLOR_ORANGE "21.80" COLOR_RESET "    |\n", -23);
    prtCent("-------------------------------");
    prtCentBackspc("|  " COLOR_ORANGE "200" COLOR_RESET " - " COLOR_ORANGE "300" COLOR_RESET "   |     " COLOR_ORANGE "33.40" COLOR_RESET "    |\n", -23);
    prtCent("-------------------------------");
    prtCentBackspc("|  " COLOR_ORANGE "301" COLOR_RESET " - " COLOR_ORANGE "600" COLOR_RESET "   |     " COLOR_ORANGE "51.60" COLOR_RESET "    |\n", -23);
    prtCent("-------------------------------");
    prtCentBackspc("|  " COLOR_ORANGE "601" COLOR_RESET " - " COLOR_ORANGE "900" COLOR_RESET "   |     " COLOR_ORANGE "54.60" COLOR_RESET "    |\n", -23);
    prtCent("-------------------------------");
    prtCentBackspc("|  " COLOR_ORANGE "900 above" COLOR_RESET "   |     " COLOR_ORANGE "57.10" COLOR_RESET "    |\n", -15);
    prtCent("-------------------------------");
    printf("\n");
    prtCent("*Disclaimer : Rates are subjected to change.");

    printf("\n");
    prtCentBackspc( COLOR_CYAN "Enter your usage in killowatt-hours (kWh): " COLOR_YELLOW_SOFT, -5);
    fgetStr(kilowatt, 10);
    printf(COLOR_RESET);
    if (!check_digit(kilowatt) || strlen(kilowatt) == 0) {
        printf("\n\n" COLOR_RED);
        prtCent("Value is invalid. Please try again.");
        printf(COLOR_RESET "\n");
        _getch();
        return CALCULATOR;
    }

    float usage = strtof(kilowatt, NULL); 

    amt = calculate_amount(usage);

    sst = amt * 0.08f; 
    total_amount = round((amt +sst)*10.0f) / 10.0f; 

    dsp_receipt(userDetail.fullname,  userDetail.username, total_amount, usage, sst, amt);

    do{
        printf("\n\n");
        prtCentBackspc("Do you want to print the receipt [Y/N]? : ", 0); 
        fgetStr(cont, 3);

        cont[0] = toupper(cont[0]);
        if (!strcmp(cont, "N")) {
            break;
        }
        else if (!strcmp(cont,"Y")) {
            printing_receipt(userDetail.fullname, userDetail.username, total_amount, usage, sst, amt);
            printf("\n\n" COLOR_LIME);
            prtCent("Receipt printed");
            printf(COLOR_RESET "\n");

            prtCentBackspc("", 23);
            _getch();
            break;
        }
        else {
            printf("\n" COLOR_RED);
            prtCentBackspc("Invalid Selection! Please try again.", 0);
            printf(COLOR_RESET);

            _getch();
        }
    } while (1);

    return MENU_USER;
}


menuState helpSection () {
    titleHeader();

    prtCent("-----------------------------------------");
    prtCentBackspc("<(# =========== " COLOR_YELLOW "HELP DESK" COLOR_RESET " =========== #)>\n", -8);
    prtCent("-----------------------------------------");
    printf("\n\n");

    prtCentBackspc(COLOR_CYAN "For assistance, please contact: \n" COLOR_RESET, -8);
    prtCent("-----------------------------------------------");
    printf("\n");
    prtCentBackspc(COLOR_YELLOW_SOFT "Mr. Lauh: " COLOR_PURPLE "+60 11-27605244\n" COLOR_RESET, -5);
    prtCentBackspc(COLOR_PURPLE "s251021944@studentmail.unimap.edu.my " COLOR_RESET, -15);

    printf("\n\n");
    prtCentBackspc("", 23);
    _getch();
    printf("\n\n");
    return MENU_USER;
}


//#----------------PARTIAL OUTPUT FUNCTIONS-------------#//

void titleHeader () {
	system("cls");
    printf("\n\n" COLOR_RESET);		//Reset text colour

    time_t night = time(NULL);      //Purely easter egg
    struct tm *nightmode = localtime(&night); 
    if (nightmode -> tm_hour >= 0 && nightmode -> tm_hour < 4)
        prtCentBackspc(COLOR_GREEN_LIGHT "[ NIGHT MODE: ACTIVE ]\n\n" COLOR_RESET, -12);

    prtCent("#=-------------------------------------------=#");
    prtCentBackspc("|      " COLOR_BLUE "UniMAP's Electric Bill Calculator" COLOR_RESET "      |\n", -5);
    prtCentBackspc("|           " COLOR_BLUE "Hostel Volt-Track " COLOR_INDIGO "[V4.0]" COLOR_RESET "          | \n", -10);
    prtCent("#=-------------------------------------------=#");
    printf("\n\n");

    return;
}


int printing_receipt (char name[], char user[], float total_amount, float usage, float sst, float amt) {
    
    int margin = 21; 
    int margin1 = 11; 

    FILE *pFile = fopen("Bill Receipt.txt", "w");

    if (pFile == NULL){
        printf("File cannot be open.");
        return 1; 
    }

    fprintf(pFile, "\n\n");
    fprintf(pFile, "%*s%s\n", margin, " ", "-------------------------------------");
    fprintf(pFile, "%*s%s\n", margin, " ", "|                                   |");
    fprintf(pFile, "%*s%s\n", margin, " ", "|      BUMITA RESIDENCE RECEIPT     |");
    fprintf(pFile, "%*s%s\n", margin, " ", "|                                   |");
    fprintf(pFile, "%*s%s\n", margin, " ", "-------------------------------------");
    fprintf(pFile, "\n");

    fprintf(pFile, "%*s%s\n", margin1, " ", "=========================================================");

    fprintf(pFile, "%*s%s%s\n", margin1, " ",    "Name                          :  ", name); 
    fprintf(pFile, "%*s%s%s\n", margin1," ",     "Username                      :  ", user);

    get_time();
    fprintf(pFile,                           "%11sDate                          :  %d/%d/%d"," ", \
            current_time -> tm_mday, current_time -> tm_mon + 1, current_time -> tm_year + 1900);
    fprintf(pFile, "\n%*s---------------------------------------------------------\n", margin1, "");

    fprintf(pFile, "%*s%s%.0f\n", margin1, " ", "Electricity consumption (kWh) : ", usage);
    fprintf(pFile, "%*s%s%.2f\n", margin1," ",    "Subtotal                      : RM", amt);
    fprintf(pFile, "%*s%s%.2f\n", margin1, " ",   "Service Tax (8%)              : RM", sst); 
    fprintf(pFile, "%*s%s%.2f\n", margin1, " ",   "The total charge              : RM", total_amount); 
    
    fclose(pFile);

    return 0;
}


void dsp_receipt (char fullname[], char username[], float total_amount, float usage, float sst, float amt)
{
    int margin = 0, margin1 = 3; 

    printf("\n\n");
    prtCentBackspc("-------------------------------------\n", margin);
    prtCentBackspc("|                                   |\n", margin); 
    prtCentBackspc("|      " COLOR_BLUE "BUMITA RESIDENCE RECEIPT" COLOR_RESET "     |\n", -5);
    prtCentBackspc("|                                   |\n", margin);
    prtCentBackspc("-------------------------------------\n", margin);
    printf("\n"); 
    prtCentBackspc("=========================================================\n", margin); 
    prtCentBackspc(COLOR_YELLOW_SOFT "Name                       " COLOR_RESET, margin1);
    printf(": %s\n", fullname); 
    prtCentBackspc(COLOR_YELLOW_SOFT "Username                   " COLOR_RESET, margin1);
    printf(": %s\n", username);
    prtCentBackspc(COLOR_YELLOW_SOFT "Date                       " COLOR_RESET, margin1);
    get_time();
    printf(": %d/%d/%d\n", current_time -> tm_mday, current_time -> tm_mon + 1, current_time -> tm_year + 1900);
    prtCentBackspc("---------------------------------------------------------\n", margin);
    prtCentBackspc(COLOR_CYAN "Electricity consumed (kWh) " COLOR_RESET,margin1);
    printf(": %.0f\n", usage); 
    prtCentBackspc(COLOR_CYAN "Subtotal                   " COLOR_RESET, margin1);
    printf(": RM%.2f\n", amt);
    prtCentBackspc(COLOR_CYAN "Service tax                " COLOR_RESET, margin1); 
    printf(": RM%.2f\n", sst); 
    prtCentBackspc(COLOR_CYAN "Total charge               " COLOR_RESET, margin1); 
    printf(": RM%.2f\n\n", total_amount);  

    return; 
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


int check_phonenumFmt (char str[]){
    int len = strlen(str);
    if (len == 0)   //Allow empty input fallthrough for updateDetails
        return 0;
    
    for(int i = 0; i < len; i++){
        //Only checks for - at index 3, the rest simply check for digit
        if(i == 3){
            if(str[i] != '-' && !isdigit(str[i])) 
            return 1;
        }else {
            if(!isdigit(str[i])) 
            return 1;
        }
    }
    return 0;
}


int check_emailFmt(char str[]) {
        int aliasPos = -1, fullstpPos = -1;
        int len = (int) strlen(str) - 1;

        if (len <= 0) return 1;      //for updateDetails fall through if blank space is inputted
        if (!isalnum(str[0])) return 0;     //if no fallthrough, check if 1st char is symbol

        for (int i = 1; i < len; i++) {
            if (isspace(str[i])) return 0;      //email shld never have space
            else if (str[i] == '@') {
                if (aliasPos != -1) return 0;   //if @ position is alr updated, return out as there is a 2nd @
                else aliasPos = i;
            }
            else if (str[i] == '.') fullstpPos = i;     //update . position if found
        }
        
        // IF ( @ is not found ) OR ( . is not found ) OR ( position of @ is behind . ) OR ( . is the last char) 
        if (aliasPos == -1 || fullstpPos == -1 || aliasPos > fullstpPos || fullstpPos == len) {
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



//#----------------AUTHENTICATION FUNCTIONS-------------#//

int register_user (char username[], char fullname[], char password[], char phoneNum[], char email[]) {
    FILE *targetFile = fopen ("Account Data.txt", "a"); 
    FILE *readFile = fopen("Account Data.txt", "r");

    if (targetFile == NULL || readFile == NULL){    //Check for file open error
        printf("File cannot be opened"); 
        return 0; 
    }

    char storeUser[30];
    char dummy[90];

    while (fgets(storeUser, sizeof(storeUser), readFile)) {
		fgets(dummy, sizeof(dummy), readFile); 
		fgets(dummy, sizeof(dummy), readFile); 
		fgets(dummy, sizeof(dummy), readFile); 
		fgets(dummy, sizeof(dummy), readFile); 	

		storeUser[strcspn(storeUser, "\n")] = '\0';

		if (!strcmp(storeUser, username) || !strcmp(username, "root")) { 
            // if same username found, its already registered
            fclose(targetFile); 
			return 0;
		}
    }

    //register the user
    fprintf(targetFile, "%s\n", username);
    fprintf(targetFile, "%s\n", fullname);
    fprintf(targetFile, "%s\n", password);
	fprintf(targetFile, "%s\n", phoneNum);
	fprintf(targetFile, "%s\n", email);

    fclose(targetFile); 
    fclose(readFile);

    return 1;
}


int edit_user (char username[], char fullname[], char password[], char phonenum[], char email[]) {
    FILE *targetFile = fopen ("Account Data.txt", "r"); 
    FILE *tempFile = fopen ("temp.txt", "w"); 

	if (targetFile == NULL || tempFile == NULL){
        printf("File cannot be opened"); 
        return 0; 
    }
	
	char storeUser[30];
	char storeName[90];
	char storePass[30];
	char storePhoneNum[30];
	char storeEmail[30];
	int found = 0;

	while (fgets(storeUser, sizeof(storeUser), targetFile)) {
		fgets(storeName, sizeof(storeName), targetFile); 
		fgets(storePass, sizeof(storePass), targetFile); 
		fgets(storePhoneNum, sizeof(storePhoneNum), targetFile); 
		fgets(storeEmail, sizeof(storeEmail), targetFile); 	

		storeUser[strcspn(storeUser, "\n")] = '\0';
		storeName[strcspn(storeName, "\n")] = '\0';
		storePass[strcspn(storePass, "\n")] = '\0';
		storePhoneNum[strcspn(storePhoneNum, "\n")] = '\0';
		storeEmail[strcspn(storeEmail, "\n")] = '\0';

		if (!strcmp(storeUser, username)) { 
            // if its same usename, its the same user
            fprintf(tempFile, "%s\n", username);
            if (strlen(fullname) > 0) {
                fprintf(tempFile, "%s\n", fullname);
            }
            else {
                fprintf(tempFile, "%s\n", storeName);
                fullname = storeName;
            }
            if (strlen(password) > 0) {
                fprintf(tempFile, "%s\n", password);
            }
            else {
                fprintf(tempFile, "%s\n", storePass);
                password = storePass;
            }
            if (strlen(phonenum) > 0) {
                fprintf(tempFile, "%s\n", phonenum);
            }
            else {
                fprintf(tempFile, "%s\n", storePhoneNum);
                phonenum = storePhoneNum;
            }
            if (strlen(email) > 0) {
                fprintf(tempFile, "%s\n", email);
            }
            else {
                fprintf(tempFile, "%s\n", storeEmail);
                email = storeEmail;
            }
            found = 1;
		}
		else {
            //else directly copy
			fprintf(tempFile, "%s\n", storeUser);
			fprintf(tempFile, "%s\n", storeName);
			fprintf(tempFile, "%s\n", storePass);
			fprintf(tempFile, "%s\n", storePhoneNum);
			fprintf(tempFile, "%s\n", storeEmail);
		}
	}

	fclose(targetFile);
	fclose(tempFile);

	if (found) {
        if (remove("Account Data.txt") != 0) {
            perror("Error deleting original file");
        }
        if (rename("temp.txt", "Account Data.txt") != 0) {
            perror("Error renaming temp file");
        }

        //Recopy new user data into struct
        strcpy(userDetail.fullname, fullname);
        strcpy(userDetail.password, password);
        strcpy(userDetail.phonenum, phonenum);
        strcpy(userDetail.email, email);

        return 1;
    }
    
	remove("temp.txt");
    return 0;
}


int auth_user (char *username, char *password) {   
    FILE *targetFile = fopen ("Account Data.txt", "r");

	//Check if file couldnt be opened
    if (!targetFile) {
    	targetFile = fopen ("Account Data.txt", "w");		//if true, create file first
		targetFile = fopen ("Account Data.txt", "r");
	}

    char storeUser[30]; 
    char storeName[90];
    char storePass[30]; 
	char storePhoneNum[30];
	char storeEmail[30];
    int login = 0; 

	//Auth for root admin
	if (!strcmp(username, "root") && !strcmp(password, "0000")) {	
		strcpy(storeUser, "root");
		strcpy(storeName, "ADMIN");
		strcpy(storePass, "0000");
		strcpy(storePhoneNum, "-");
		strcpy(storeEmail, "-");
		login = 1;
	}
	else {
		//Loop through every 5 rows of users to auth
		while (fgets(storeUser, sizeof(storeUser), targetFile)) {
			fgets(storeName, sizeof(storeName), targetFile);
			fgets(storePass, sizeof(storePass), targetFile); 
			fgets(storePhoneNum, sizeof(storePhoneNum), targetFile); 
			fgets(storeEmail, sizeof(storeEmail), targetFile); 

			storeUser[strcspn(storeUser, "\n")] = '\0'; 
			storeName[strcspn(storeName, "\n")] = '\0'; 
			storePass[strcspn(storePass, "\n")] = '\0'; 
			storePhoneNum[strcspn(storePhoneNum, "\n")] = '\0'; 
			storeEmail[strcspn(storeEmail, "\n")] = '\0'; 

			if (strcmp(username, storeUser) == 0 && strcmp(password, storePass) == 0){
				login = 1; 
				break; 
			}
		}
	}
    fclose(targetFile); 

	//Store account info into userDetails struct for this session
	strcpy(userDetail.username, storeUser);
    strcpy(userDetail.fullname, storeName);
	strcpy(userDetail.password, storePass);
	strcpy(userDetail.phonenum, storePhoneNum);
	strcpy(userDetail.email, storeEmail);

    return login; 
}



//#----------------UTILITY FUNCTIONS-------------#//

void get_time () {
    now = time(NULL); 
    current_time = localtime(&now);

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


float calculate_amount(float usage)
{
    float amt;

     if(usage > 0 && usage <= 200)
        amt = (usage * 21.8f) / 100.0f;
    else if(usage > 200 && usage <= 300)
        amt = 43.6f + ((usage - 200.0f) * 33.4f) / 100.0f;
    else if(usage > 300 && usage <= 600)
        amt = 77.0f + ((usage - 300.0f) * 51.6f) / 100.0f;
    else if(usage > 600 && usage <=900)
        amt = 231.8f + ((usage - 600.0f) * 54.6f) / 100.0f;
    else if(usage > 900)
        amt = 395.6f + ((usage - 900.0f) * 57.1f) / 100.0f;
    else
       printf("Something Went Wrong Please Fix ! :)");

    return amt;
}


void fgetStr (char* handledStr, int n) {
    char tempStr[100]= "0";     // Hence max length of str is 100 in whole program
    fgets(tempStr, 100, stdin); 

    //Flush residue extra input in buffer
    if (strchr(tempStr, '\n') == NULL && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }

    tempStr[strcspn(tempStr, "\n")] = 0;     // find index of \n and replace \n with 0
    check_input_spacing(tempStr);

    strncpy(handledStr, tempStr, n-1);  
    handledStr[n-1] = '\0';     //place null terminator in last index

    return;
}


void prtCent (char* inputStr) {
    winSize size = getWindowSize();
    int spacing = (size.width - (int) strlen(inputStr))/2;
    if (spacing < 0) spacing = 0;
    printf("%*s%s\n", spacing, "", inputStr);

    return;
}


void prtCentBackspc (char* inputStr, int bkspc) {
    winSize size = getWindowSize();
    int spacing = (size.width - (int) strlen(inputStr))/2 - bkspc;
    if (spacing < 0) spacing = 0;
    printf("%*s%s", spacing, "", inputStr);     //note: LACKING \n NEWLINE

    return;
}


int passwordMask (char* password) {
    int i = 0, c = 0;

    while (i <= 30)
    {
        password[i] = (char) getch();
        c = password[i];
        if(c == 13)     //Enter key
            break;
        else if(c == 8) // Backspace
        {
            if (i > 0) { // dont backspace if at the start
                i--;
                // move back cursor, print a space forward to erase, then move back cursor agn
                printf("\b \b"); 
            }
            continue;
        }
        printf("*");
            i++;
    }
    password[i] = '\0';     //place null terminator at last index

    printf("\n");
    return 0;
}


void exitApp () {
	printf(COLOR_GREEN_LIGHT "\n\n");
	prtCent("Thank you for using UniMAP's Electric Bill Calculator!");
	prtCent("Exiting now.");
    printf(COLOR_RESET "\n");
	prtCentBackspc("", 23);	
	_getch();

    return;
}



/***
 * 29TH DEC 2025 DAY 1
 * DONE UTILITIES --> centered printf func & manual backspaced ver, UI main header func, coloured text
 * DONE UI --> startMenu, loginMenu, registerMenu, userMenu
 * XXX PENDING --> fgets input for all menus, import validation funcs, txt receipt
 * 
 * 30TH DEC 2025 DAY 2
 * Wrote main() algorithm
 * MODIFIED UTILITIES --> Fixed prtCent formula, getTime
 * DONE UI --> Display portion of calculator, HALF of helpSection
 * XXX PENDING --> fgets input for all menus, implement validation funcs, printing_receipt, passwordMask
 * 
 * 31ST DEC 2025 DAY 3
 * Fully implemented fgetStr with validation, acc registration / login, and passwordMask
 * Fixed menu return bugs in main loop, created struct for storing username, password, name, phonenum
 * DONE UTILITIES --> auth_user, register_user, validation funcs, fgetStr
 * DONE UI --> helpSection, accountDetails
 * XXX PENDING --> Refactor main(), electric bill table, implement printing_receipt, recheck all inputs for validation
 * 
* 1ST JAN 2026 DAY 4
 * Refactored main() with enums to use switch case, 
 * DONE --> implemented printing_receipt, completed calculator(), made table for consumption rates
 *          modified register_user to check for duped username, modified auth_user to check for root account
 * CREATED --> display receipt in cmd, calculate_amount, updateDetails, edit_user to process updateDetails, 
 *             add small details in titleheader
 * 
 * 2ND JAN 2026 DAY 5
 * pre-Final adjustments and debugging
 * Checked validation, Created check_non_alpha & check_emailFmt for updateDetails, check_emailFmt for register_menu
 * 
 * 3RD JAN 2026 DAY 6
 * Testing and adjustments
 * Rearranged all functions based on respective purpose
 *  
 * 4TH JAN 2026 DA 7
 * Fixed phonenum enabling input with only symbols by replacing check_non_alpha() with check_phonenumFmt()
 ***/