/* cf-test
purpose = "Count the terminator in the output capacity and preserve surrounding bytes."
clauses = ["ctime.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <time.h>
int main() {
  tm t{};
  t.tm_hour = 13;
  t.tm_min = 7;
  t.tm_sec = 42;
  char buf[12] = "***********";
  if (strftime(buf + 1, 8, "%T", &t) || buf[0] != '*' || buf[9] != '*')
    return 1;
  if (strftime(buf + 1, 9, "%T", &t) != 8 || buf[0] != '*' || buf[10] != '*' ||
      std::strcmp(buf + 1, "13:07:42"))
    return 2;
  if (strftime(buf, 0, "%S", &t) || buf[0] != '*')
    return 3;
  if (strftime(buf, 1, "", &t) != 0 || buf[0])
    return 4;
  return 42;
}
