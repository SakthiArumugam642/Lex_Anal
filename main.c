#include "header.h"

int main(int argc,char * argv[]){
    if(argc != 2){
        printf("Error : File should be given to tokenise\n");
        return 0;
    }
    char *dot = strrchr(argv[1], '.'); // find last '.'
    if(!dot || dot == argv[1]){
        printf("Error : File has no extension\n");
        return 0;
    }
    if(strcmp(dot, ".c") != 0){
        printf("Error : File should be end with .c format\n");
        return 0;
    }
    FILE * fp = fopen(argv[1],"r");
    if(fp == NULL){
        printf("Error : File is not present\n");
        return 0;
    }
    tokenize(fp);
    return 0;
}