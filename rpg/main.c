#include <stdio.h>

int main() {
  char name[16];
  printf("Who are you? ");
  scanf("%s", &name);
  printf("Welcome, %s!\n", &name);

  return 0;
}
