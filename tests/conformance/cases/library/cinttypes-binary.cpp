/* cf-test
purpose = "Support binary integer prefixes and C23 format macros."
clauses = ["cinttypes.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cstring>
#include <inttypes.h>
static_assert(__STDC_VERSION_INTTYPES_H__ == 202311L);
int main() {
  char *last;
  wchar_t *wide;
  auto a = strtoimax("0B101010!", &last, 0);
  auto b = wcstoumax(L"+0b101010?", &wide, 2);
  if (a != 42 || b != 42 || *last != '!' || *wide != '?')
    return 1;
  return !std::strcmp(PRIbFAST16, "b") && !std::strcmp(PRIBMAX, "jB") &&
                 !std::strcmp(SCNbLEAST8, "hhb")
             ? 42
             : 2;
}
