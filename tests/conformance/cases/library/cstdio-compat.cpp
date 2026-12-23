/* cf-test
purpose = "Use the global C-compatible stream interface with formatted input and output."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <stdio.h>
int main() {
  FILE *f = tmpfile();
  if (!f)
    return 1;
  if (fprintf(f, "%s %d\n", "answer", 42) != 10)
    return 2;
  rewind(f);
  char s[10]{};
  int x = 0;
  if (fscanf(f, "%9s%d", s, &x) != 2 || s[5] != 'r' || fgetc(f) != '\n')
    return 3;
  return fclose(f) == 0 ? x : 4;
}
