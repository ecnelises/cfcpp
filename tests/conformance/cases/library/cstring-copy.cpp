/* cf-test
purpose = "Bounded copying pads with null bytes and bounded concatenation terminates the result"
clauses = ["cstring.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
int main() {
  char buf[16]{};
  std::strcpy(buf, "ab");
  std::strcat(buf, "c");
  std::strncat(buf, "def", 2);
  if (std::strcmp(buf, "abcde"))
    return 1;
  std::strncpy(buf, "hi", 5);
  return buf[2] == 0 && buf[4] == 0 && std::strncmp(buf, "high", 2) == 0 ? 42
                                                                         : 2;
}
