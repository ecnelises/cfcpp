/* cf-test
purpose = "Interleave skipped text and selected captures and copy an iterator at the final suffix."
clauses = ["re.tokiter.cnstr", "re.tokiter.incr", "re.tokiter.deref"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::string s = "0aa1bb2";
  std::regex r("([a-z])\\1");
  std::sregex_token_iterator i(s.begin(), s.end(), r, {-1, 1, 0}), last;
  const char *expect[] = {"0", "a", "aa", "1", "b", "bb", "2"};
  int k = 0;
  while (i != last) {
    if (k == 7)
      return 1;
    auto old = i++;
    if (*old != expect[k])
      return k + 2;
    ++k;
  }
  return k == 7 ? 42 : 9;
}
