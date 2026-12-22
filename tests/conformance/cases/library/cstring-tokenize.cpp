/* cf-test
purpose = "Tokenization skips leading separators and allows the separator set to change between calls"
clauses = ["cstring.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
int main() {
  char buf[] = ",,"
               "a,b+c,";
  if (std::strcmp(std::strtok(buf, ",+"), "a"))
    return 1;
  if (std::strcmp(std::strtok(nullptr, "+"), "b"))
    return 2;
  if (std::strcmp(std::strtok(nullptr, ","), "c"))
    return 3;
  return std::strtok(nullptr, ",") ? 4 : 42;
}
