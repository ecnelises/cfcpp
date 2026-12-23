/* cf-test
purpose = "Expose C time names and validate the local time round trip."
clauses = ["ctime.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <time.h>
int main() {
  time_t t = 1624116866;
  auto l = localtime(&t);
  if (!l || mktime(l) != t)
    return 1;
  char buf[96];
  if (!strftime(buf, sizeof buf, "%F %T %Z %z", l))
    return 2;
  auto text = ctime(&t);
  return text && std::strlen(text) == 25 && text[24] == '\n' ? 42 : 3;
}
