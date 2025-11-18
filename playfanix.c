#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#define EXIT_SUCCESS 0
#define ONE 1
#define JUSTPUT printf
#define AGETS fgets
#define MAXBUFFER 1000

void banner();
void whatislevel4();
void clear_input_buffer();
void whatislevel1();
void whatislevel2();
void whatislevel3();
void whatislevel4();
void athorized();
void plafanixintro();
void clean();
void repeatString(const char *text, int times);
void whatis();
void trim(char *str);
int parseLoopCommand(const char* input, char* text, int* times);
int parseJustPutCommand(const char* input, char* outputText); // 🔥 Tambahan
void repeatString(const char *text, int times) {
    if (times <= 0 || times > 1000) {
        printf("Error: maximus is 1 - 1000\n");
        return;
    }

    for (int i = 0; i < times; i++) {
        printf("%s\n", text);
    }
}

void trim(char *str) {
    char *start = str;
    while (isspace((unsigned char)*start)) start++;
    if (start != str) memmove(str, start, strlen(start) + 1);

    char *end = str + strlen(str) - 1;
    while (end >= str && isspace((unsigned char)*end)) *end-- = '\0';
}

int parseLoopCommand(const char* input, char* text, int* times) {
    char temp_input[512];
    strncpy(temp_input, input, sizeof(temp_input) - 1);
    temp_input[sizeof(temp_input) - 1] = '\0';

    if (strncmp(temp_input, "u0 SELECT loop ", 15) != 0) {
        return 0;
    }

    char* ptr = temp_input + 15;

    if (*ptr == '"') {
        ptr++;
        char* end_quote = strchr(ptr, '"');
        if (!end_quote) return 0;

        *end_quote = '\0';
        strcpy(text, ptr);

        ptr = end_quote + 1;
        char* arrow_ptr = strstr(ptr, ">>");
        if (!arrow_ptr) return 0;

        *times = atoi(arrow_ptr + 2);
        return 1;
    } else {
        char* arrow_ptr = strstr(ptr, " >> ");
        if (!arrow_ptr) return 0;

        *arrow_ptr = '\0';
        strcpy(text, ptr);
        trim(text);

        *times = atoi(arrow_ptr + 4);
        return 1;
    }

    return 0;
}


int parseJustPutCommand(const char* input, char* outputText) {
    const char* prefix = "u0 SELECT justput ";
    const char* suffix = " EndJustPut;";

    if (strncmp(input, prefix, strlen(prefix)) != 0) {
        return 0;
    }

    const char* startQuote = strchr(input, '"');
    if (!startQuote) return 0;

    startQuote++;

    const char* endQuote = strchr(startQuote, '"');
    if (!endQuote) return 0;

    int length = endQuote - startQuote;
    if (length >= 256) return 0;

    strncpy(outputText, startQuote, length);
    outputText[length] = '\0';

    const char* afterQuote = endQuote + 1;
    if (strncmp(afterQuote, suffix, strlen(suffix)) == 0) {
        return 1;
    }

    return 0;
}
void banner(){
    JUSTPUT("CREDIT (C) to farris-LIkesUdo. All project is open source\nThe creator of playfanix\n");
}


void athorized(){
    char localuser[30] = {0};
    printf("please enter password:\n");
    AGETS(localuser, sizeof(localuser), stdin);
    localuser[strcspn(localuser, "\n")] = 0;

    if(strcmp(localuser, "I-see-you") == 0){
        clean();
        whatislevel1();
    } else {
        printf("Wrong password.\n");
    }
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void plafanixintro(){
    const char *lyrics[] = {
        "too","late","to","night","to","the","bit",
        "whoareu","who","are","u",
        "if","you","come","down","to","the","salvaged",
        "save","me","save","me",
        "if","you","drain","up",
        "save","me","save","me",
        "if","you","count","that",
        "whoareu","whoareu",
        "please","a","say","that","you","know","you","know","plafanix",
        "fast","up","fast","up","to","the","plafanix","that","i","need","to","save","you"
    };
    int total = sizeof(lyrics)/sizeof(lyrics[0]);

#ifdef _WIN32
    int style[5][4] = {
        {523,587,659,698},
        {698,784,880,988},
        {784,659,587,523},
        {523,659,784,659},
        {880,784,698,587}
    };

    int beat = 300;

    for(int s=0; s<5; s++){
        int idx=0;
        for(; idx<7; idx++){
            printf("%s ", lyrics[idx]); fflush(stdout);
            Beep(style[s][idx%4], beat);
            Sleep(40);
        }
        Sleep(1000);

        for(; idx<total-13; idx++){
            printf("%s ", lyrics[idx]); fflush(stdout);
            Beep(style[s][idx%4], beat);
            Sleep(40);
        }
        Sleep(2000);
        printf("\n\n");
    }
#else
    for(int i = 0; i < total; i++) {
        printf("%s ", lyrics[i]);
        fflush(stdout);
        usleep(100000);
    }
    printf("\n\n");
#endif
}

void clean(){
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void whatislevel1() {
    while (true){
        char user[30] = "\0";
        printf("Welcome to level 1!\n");
        printf("if x = 23 + 5 * 43\nand the question is y=73 + x * x what the answer\n[A].3223\n[B].33\n[C].55\n[D].56717\n");

        printf("C:/PLAY/whatis/wtslevel1:> ");
        AGETS(user, sizeof(user), stdin);
        user[strcspn(user, "\n")] = 0;

        if(strcmp(user, "clear") == 0 || strcmp(user, "cls") == 0){
            clean();
        }
        else if(strcmp(user, "u0 SELECT D") == 0) {
            printf("Good its just easy question\n\n");
            clean();
            whatislevel2();
        }
        else if(strcmp(user, "exit") == 0){
            break;
        
        } 
    




        else {
            printf("WHAT THE FUCK what Are you doing your answer is not sens\n");
        }
    }
}

void whatislevel2(){
    while(true){
        char user[30] = "\0";
        JUSTPUT("Welcome to level 2\n");
        printf("Good its just easy question\n\n");
        printf("1kg to  newton(N) is equal to?\n[A].22\n[B].20\n[C].10 newton\n[D].i dont know\n");
        JUSTPUT("C:/PLAY/whatis/wtslevel2:> ");
        AGETS(user, sizeof(user), stdin);
        user[strcspn(user, "\n")] = 0;
        if(strcmp(user, "u0 SELECT C") == 0){
            clean();
            printf("yeah its good to be smart just be it\n\n");
            whatislevel3();
        }
        else if(strcmp(user, "clear") == 0){
            clean();
        }
        else if(strcmp(user, "exit") == 0){
            break;
        }
        else if(strcmp(user, "u0 SELECT D") == 0){
            printf("yeah i know you is idiot");
        }
        
        
        else {
            printf("wrong answer son");
        }
    }
}

void whatislevel3(){
    char user[30] = "\0";
    JUSTPUT("+Welcome to level 3+\n");
    JUSTPUT("what is the name that represent all life in this world\n");
    printf("[A].ALL LIFE IS COOL\n[B].biodiversity\n[C].population\n[D].universe\n");
    JUSTPUT("C:/PLAY/whatis/wtslevel3:> ");
    AGETS(user, sizeof(user), stdin);
    user[strcspn(user, "\n")] = 0;
    if(strcmp(user, "u0 SELECT B") == 0){
        clean();
        JUSTPUT("you are the smartest person in the world\n");
        whatislevel4();
    }
    else if(strcmp(user, "clear") == 0){
        clean();
        
    }
    else {
        printf("WHAT THE HELL THATS A forM 2 BASIC CHAPPTER YOU DONT NO IT SO IDIOT !!!!!");
    }
}

void whatislevel4(){
    char user[30] = "\0";
    printf("+--Welcome to level 4--+\nyou is the award person in the world so you need to solve this\n");
    printf("what is the best and the good system that can play in windows 7 or windows 10 or linux\n\n[A].os system that name is linux\n[B].plafanix system that can play anywhere and its better than linux or windows\n[C].kde plasma\n[D].the system freedom");
    if(strcmp(user, "u0 SELECT B") == 0){
        printf("ohhh yeah that my user :)\n");
    }
    else if(strcmp(user, "u0 SELECT C") == 0){
        printf("please :( why you dont know it i,m so sad :(");
    }
    else if(strcmp(user, "u0 SELECT D") == 0){
        printf("NO but yeah its the slogan of the system that you play\nits actually a clue :)\n");
    }
    else{
        printf("NO its wrong but ok but hmm maybe you need rest\n");
    }

}


void whatis() {
    while (true) {
        char user[100] = "\0"; 

        JUSTPUT("C:/PLAY/whatis/:> ");
        AGETS(user, sizeof(user), stdin);
        user[strcspn(user, "\n")] = 0;

        if (strcmp(user, "--help") == 0 || strcmp(user, "help") == 0) {
            JUSTPUT("welcome to zambaaa LINUx playgame\n");
            JUSTPUT("This is mind question game that you want to play\n");
            JUSTPUT("This level will not show any clue or answer. Answer will give at the end game\n");
            JUSTPUT("Please type wtslevel1 and the password I-see-you\n\n\n");
            printf("+------------control log system------------+\n");
            printf("for enter anwer type\nu0 SELECT YourAnswer\n\nif you want to clean the upper\njust type clear or cls\n\n");
        }
        else if(strcmp(user, "ipconfig") == 0 || strcmp(user, "ifconfig") == 0){
            #ifdef _WIN32
                system("ipconfig");
            #else 
                system("ifconfig");
            #endif
        }
        else if(strcmp(user, "cls") == 0 || strcmp(user, "clear") == 0){
            #ifdef _WIN32
                system("cls");
            #else 
                system("clear");
            #endif
        }
        
        
        else if(strcmp(user, "wtslevel1") == 0){
            athorized();
        }
        else if(strcmp(user, "clear") == 0){
            clean();
        }
        else if (strcmp(user, "quit") == 0 || strcmp(user, "exit") == 0) {
            break;
        } 
        else if(strcmp(user, "u0 SELECT pwd") == 0 || strcmp(user, "pwd --in") == 0){
            printf("your system is now on whatis main or control panel\nfor main plafanix whatis game\n\n");
            printf("your real system is now on\n");
            system("cd");
        }
        
        
        
        
        else {
            char text[256];
            int times;
            if (parseLoopCommand(user, text, &times)) {
                repeatString(text, times);
            } else if (parseJustPutCommand(user, text)) {
                printf("%s\n", text);
            } else {
                printf("invalid command\n");
            }
        }
    }
}

int main() {
    JUSTPUT("CREDIT (C) to farris-LIkesUdo. All project is open source\nThe creator of playfanix\n");

    while (true) {
        char user[100] = "\0";
        JUSTPUT("C:/PLAY/:> ");
        AGETS(user, sizeof(user), stdin);
        user[strcspn(user, "\n")] = 0;
        
        if (strcmp(user, "quit") == 0 ||
            strcmp(user, "exit") == 0 ||
            strcmp(user, "q") == 0 ||
            strcmp(user, "e") == 0) {
            break;
        }
        else if (strcmp(user, "whatis") == 0) {
            whatis();
        }
        else if(strcmp(user, "cls") == 0 || strcmp(user, "clear") == 0){
            clean();
        }
        
        else if (strcmp(user, "ls") == 0 || strcmp(user, "dir") == 0) {
#ifdef _WIN32
            system("dir");
#else
            system("ls");
#endif
        }
        else if(strcmp(user, "") == 0){
            continue;
        }
        else if(strcmp(user, "ipconfig") == 0 || strcmp(user, "ifconfig") == 0){
#ifdef _WIN32
            system("ipconfig");
#else
            system("ifconfig");
#endif
        }
        else if(strcmp(user, "whoami") == 0){
            system("whoami");
        }
        else if(strcmp(user, "SELECT FANIX intro") == 0){
            plafanixintro();
        }
        else if(strcmp(user, "help") == 0 || strcmp(user, "--help") == 0){
            JUSTPUT("Welcome to plafanix\nThis is terminal game or TG plafanix\nstand for play farris Unix and farris is my name\nthis terminal have game like whatis, zaaa plafanix is my solo project\n for fun using c by 14 year old boy\n");
            JUSTPUT("and i hope you can enjoy it for free and customizable\n\n\n\n");
            JUSTPUT("This is command maybe you needed\n\n");
            printf("%-50s%s\n", "whatis", "for play whatis game\n");
            printf("%-50s%s\n", "u0 SELECT loop \"your parameter\" >> num", "for looping and you do not edit this\n");
            printf("%-50s%s\n", "u0 SELECT justput \"text\" EndJustPut;", "to display custom text\n\n\n"); // 🔥 Tambahan
            printf("command log system\n\n\n");
            printf("type --open banner plf for banner and credit system\n");
            printf("pwd for check working directory\nif want check network system just type net\nif want check your ip adresss type ipconfig\n\n");
            printf("type \"whoami\" if want check are you user?\n");
            
        }
        else if(strcmp(user, "pwd") == 0){
            printf("working directory\n");
            system("cd");
        }
        else if(strcmp(user, "--die_sm user complete") == 0){
            printf("go die bro system +---plafanix---+ not exit");
        }
        else if(strcmp(user, "net") == 0){
            system("net");
        }
        else if(strcmp(user, "fuck you") == 0){
            printf("How dare you give your fuck to me i will kill you           :(\n");
        }
        else if(strcmp(user, "--open banner plf") == 0){
            banner();
        }

        
        
        else {
            char text[256];
            int times;
            if (parseLoopCommand(user, text, &times)) {
                repeatString(text, times);
            } else if (parseJustPutCommand(user, text)) {
                printf("%s\n", text);
            }
             
            else {
                printf("%s <= is not recognised as command in this terminal\n", user);
            }
        }
    }

    return EXIT_SUCCESS;
}