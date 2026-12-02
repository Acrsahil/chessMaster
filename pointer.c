#include <stdio.h>

void concat_strings(char *str1, const char *str2) {

  char * ptr  = str1;
  while(*(ptr) != '\0' ){
    ptr++;
  }

  char * ptr2 = str2;
  while(*(ptr2) != '\0'){
    *(ptr) = (*ptr2);
    ptr++;
    ptr2++;
  }
  *(ptr) = '\0';
}

int main(){
  char first_string[50] = "sahil";
  char *second_string = " Acharya";

  printf("Final String is %s",first_string);
  concat_strings(first_string,second_string);
  
  
  printf("Final String is %s",first_string);
}
