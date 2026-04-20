#include <stdio.h>
#include <string.h>

#define MAX 1024

int matching_pair(char open, char close){
    if(open=='(' && close==')') return 1;
    if(open=='{' && close=='}') return 1;
    if(open=='[' && close==']') return 1;
    return 0;
}

int main(){
    char input[MAX];
    int ncase=1;

    while(fgets(input, sizeof(input), stdin)){
        input[strcspn(input,"\n")]=0;

        char stack[MAX];
        int top=-1, maxStackSize=0, balance=1;

        for(int i=0; input[i]!='\0'; i++){
            char c = input[i];

            if(c=='(' || c=='{' || c=='['){
                stack[++top]=c;
                int currSize= top+1;
                maxStackSize=(currSize>maxStackSize)?currSize:maxStackSize;
            } else if(c==')' || c=='}' || c==']'){
                if(top==-1){
                    balance=0;
                    break;
                }
                char pop=stack[top--];

                if (!matching_pair(pop,c)){
                    balance=0;
                    break;
                }
            }
        }
        if (top!=-1) balance=0;

        if(balance){
            printf("\n%d: Balanced. Maximum stack size = %d.", ncase, maxStackSize);
        } else{
            printf("\n%d: Not balanced.", ncase);
        }
        ncase++;

    }
    return 0;
} 