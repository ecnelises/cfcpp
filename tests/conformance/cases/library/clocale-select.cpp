/* cf-test
purpose = "Restore a mixed C locale from the string returned for all categories."
clauses = ["clocale.syn", "cstdlib.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdlib>
#include <cstring>
#include <locale.h>
int main() {
  if (MB_CUR_MAX != 1 || std::strcmp(setlocale(LC_CTYPE, nullptr), "C"))
    return 1;
  if (!setlocale(LC_CTYPE, "C.UTF-8") || MB_CUR_MAX != 4)
    return 2;
  char prior[64];
  std::strcpy(prior, setlocale(LC_ALL, nullptr));
  if (setlocale(LC_TIME, "garbage"))
    return 3;
  setlocale(LC_ALL, "C");
  if (MB_CUR_MAX != 1)
    return 4;
  setlocale(LC_ALL, prior);
  return MB_CUR_MAX == 4 && *localeconv()->decimal_point == '.' ? 42 : 5;
}
