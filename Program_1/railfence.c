#include<stdio.h>

int main(){

char userInput[200];
char s1[200],s2[200];

printf("Enter the sentence: ");
//scanf("%s", userInput);
gets(userInput);
for(int i=0,k=0,j=0; userInput[i]!='\0';i++){
if(i%2!=0){
  s1[k]=userInput[i];
  k++;
  }
 if(i%2==0){
  s2[j]=userInput[i];	
  j++;
  }
}

 printf("Encrypted text: %s%s \n",s1,s2);
 return 0;
}
