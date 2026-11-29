# include <stdio.h>
# include <ctype.h>
# include <string.h>

void check_input_spacing (char *spc); 
int check_alpha (char Name[]);
int check_digit (char Num[]);
int check_alpha_digit (char Username[]);

int main ()
{
    char Name[50];
    char Username[50]; 
    char Num[50]; 

    printf("Enter Full Name\t: ");
    fgets(Name, 50, stdin);
    Name[strcspn(Name, "\n")] = '\0'; 
    check_input_spacing(Name);

    printf("Enter Username\t: "); 
    fgets(Username, 50, stdin); 
    Username[strcspn(Username, "\n")] = '\0'; 
    check_input_spacing(Name);

    printf("Enter Usaged\t: "); 
    fgets(Num, 50, stdin); 
    Num[strcspn(Num, "\n")] = '\0'; 
    check_input_spacing (Num);
    
    if (!check_alpha(Name))
        printf("Invalid Name\n"); 

    if (check_alpha_digit(Username)){
        printf("Successfully Register\n"); 
    }else 
        printf("Invalid Username\n");  

    if (check_digit(Num)){
        printf("Valid ");
    }else 
        printf("Invalid");

    
    return 0; 
}

int check_alpha (char Name[]){

    for (int i = 0; Name[i] != '\0'; i++){

        if (!isalpha(Name[i]) && !isspace(Name[i]) && !ispunct(Name[i]))
            return 0;
        
    }

    return 1; 
}

int check_digit (char Num[]){

    for (int i = 0; Num[i] != '\0'; i++){

        if(!isdigit(Num[i]))
            return 0; 
    }

    return 1; 
}

int check_alpha_digit (char Username[])
{
    for (int i = 0; Username[i] != '\0'; i++){

        if(!isalnum(Username[i]) && !isspace(Username[i]))
            return 0; 
    }

    return 1; 
}

void check_input_spacing (char *spc)
{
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
}