/* cf-test
purpose = "Stop a freestanding copy at the delimiter and wipe the buffer explicitly."
clauses = ["cstring.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <string.h>
int main() {
  unsigned char b[8] = {};
  if (memccpy(b, "a:b", ':', 3) != b + 2 || b[2])
    return 1;
  if (memccpy(b, "xyz", ':', 3) || b[2] != 'z')
    return 2;
  return memset_explicit(b, 42, 3) == b && b[2] == 42 && b[3] == 0 ? 42 : 3;
}
