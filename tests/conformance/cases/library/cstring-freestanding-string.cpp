/* cf-test
purpose = "Compose string operations and compare bytes as unsigned values in a freestanding image."
clauses = ["cstring.syn"]
mode = "run"
result = 42
*/
#include <string.h>
int main() {
  char x[24];
  strcpy(x, "A");
  strcat(x, "BC");
  strncat(x, "DEF", 2);
  if (strlen(x) != 5 || strcmp(x, "ABCDE"))
    return 1;
  if (strncmp(x, "ABCYX", 3) || strncmp(x, "ABCYX", 5) >= 0)
    return 2;
  if (!strstr(x, "CD") || strrchr(x, 'E') != x + 4)
    return 3;
  if (strspn(x, "ACB") != 3 || strcspn(x, "DE") != 3)
    return 4;
  char high[] = {char(255), 0};
  if (strcmp(high, "Z") <= 0 || strncmp(high, "Z", 0))
    return 5;
  strncpy(x, "42", 5);
  return x[0] == '4' && x[1] == '2' && !x[4] ? 42 : 6;
}
