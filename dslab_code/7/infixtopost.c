#include <stdio.h>

int precedence(char op){
    if(op=='^') return 3;
    if(op=='*' || op=='/') return 2;
    if(op=='+'|| op=='-') return 1;
    return 0;
}

int main(){
    int stacktop=-1,posttop=-1;
    char infix[100]="2+1*2-(2*2))",postfix[100],stack[100];
    for(int i=0;infix[i]!='\0';i++){
        if (infix[i]>='0' && infix[i]<='9'){
            postfix[++posttop]=infix[i];
        }
        else if (infix[i]=='('){
            stack[++stacktop]='(';
        }
        else if (infix[i]==')'){
            while (stacktop!=-1 && stack[stacktop]!='('){
                postfix[++posttop]=stack[stacktop--];
            }
            if(stacktop!=-1){
                stacktop--;
            }else{
                printf("mismatched parenthesis");
                return -1;
            }
        }
        else{
                while (stacktop!=-1 && precedence(stack[stacktop])>=precedence(infix[i])){
                    postfix[++posttop]=stack[stacktop--];
                }
                stack[++stacktop]=infix[i];
        }
    }
    while (stacktop!=-1){
        postfix[++posttop]=stack[stacktop--];
        if (stack[stacktop]=='(' )
        {
            printf("paren mismathc");
            return -1;
        }
        
    }
    postfix[++posttop]='\0';
    printf("infix:%s\npostfix:%s\n",infix,postfix);
    return 0;
}