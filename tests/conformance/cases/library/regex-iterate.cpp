/* cf-test
purpose = "Retry nonempty matches at the same position and retain absolute offsets and prefix gaps."
clauses = ["re.regiter.cnstr", "re.regiter.incr", "re.regiter.deref"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::string s = "1 a2";
  std::regex r("(|[a-z])");
  std::sregex_iterator i(s.begin(), s.end(), r), last;
  int pos[] = {0, 1, 2, 2, 3, 4};
  const char *gaps[] = {"", "1", " ", "", "", "2"};
  int k = 0;
  while (i != last) {
    if (k == 6 || i->position() != pos[k] || i->prefix() != gaps[k])
      return k + 1;
    auto old = i++;
    if (old->length() != (k == 3))
      return k + 10;
    ++k;
  }
  return k == 6 ? 42 : 7;
}
