/* cf-test
purpose = "Format the ISO week year around a calendar year boundary."
clauses = ["ctime.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <ctime>
int main() {
  std::time_t a = 1609459200;
  std::time_t b = 1546214400;
  char s[80];
  auto f = "%F %G-W%V-%u %U %W %j %g %C %Om %Ey";
  if (!std::strftime(s, sizeof(s), f, std::gmtime(&a)) ||
      std::strcmp(s, "2021-01-01 2020-W53-5 00 00 001 20 20 01 21"))
    return 1;
  if (!std::strftime(s, sizeof(s), f, std::gmtime(&b)) ||
      std::strcmp(s, "2018-12-31 2019-W01-1 52 53 365 19 20 12 18"))
    return 2;
  return 42;
}
