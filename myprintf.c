#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>


// prototype functions
void printff(const char*, ...);
void parseFormatString(const char*, va_list*);
void handleSpecifier(char, va_list*);
char* num2str(int);


// custom printf function
void printff(const char* format, ...){
    va_list list; // stores all extra arguments (...) passed to printff func
    va_start(list, format); // initializes the variadic argument list

    const char *temp = format; // for string traversing 

    parseFormatString(temp, &list);
    
    va_end(list);
}

// traverses the format string and detects format specifiers
void parseFormatString(const char* temp, va_list* list){

    while (*temp != '\0'){

        while(*temp != '%' && *temp != '\0'){
            fputc(*temp, stdout);
            temp++;
        }

        if(*temp == '\0')
            break;

        temp++; // move to format specifier

        handleSpecifier(*temp, list);
        
        temp++;
    }
}

// handles %d (signed and unsigned integer) %s %c
void handleSpecifier(char temp, va_list* list){
    int num = 0;
    char* s;

    switch (temp){
    case '\0':
        break;

    case 'd':
        num = va_arg(*list, int); // fetch next integer argument
        if(num < 0){
            putc('-', stdout);
            num = -num; // to make it positive
        }
        fputs(num2str(num), stdout);
        break;
    case 'c':
        num = va_arg(*list, int);
        fputc(num, stdout);
        break;

    case 's':
        s = va_arg(*list, char*); // fetch next string argument
        fputs(s, stdout);
        break;
    
    default:
        fputs("\nWrong format specifier\n", stderr);
        break;
    }

}

// converts integer to string
char* num2str(int num){
    static char buffer[25];
    char *ptr = &buffer[24]; // start from end of buffer for reverse number storing
    *ptr = '\0';

    if (num == 0)
        return "0";

    while (num>0){
        char ch = (num%10) +'0'; //eg -> 2 + '0' = 2 + 48 = 50 = '2'
        ptr--;
        *ptr = ch; // store digit char in buffer
        num = num/10;
    }
    
    return ptr; // returns pointer to first digit of the number string -> // eg -> x x x '3' '0' '\0' , ptr points to '3'
}

int main(){

    int num = -30;
    char ch = 'A';
    char* str = "APPLE";

    printff("Hello, %d %s and %c letter", num, str, ch);
    
    return 0;
}
