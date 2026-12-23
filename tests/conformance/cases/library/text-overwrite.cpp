/* cf-test
purpose = "A resize operation passes the requested bound to the callback and appends the terminator at the returned count."
clauses = ["string.capacity"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <string>
int main() {
  std::string s = "abc";
  s.resize_and_overwrite(21, [](char *p, std::size_t n) {
    p[n - 1] = '?';
    p[3] = '-';
    return 4;
  });
  return s == "abc-" ? 42 : 1;
}
