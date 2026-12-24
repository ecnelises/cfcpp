/* cf-test
purpose = "Deduce the character type and preserve copies across swaps, moves and locale changes."
clauses = ["re.regex", "re.regex.locale", "re.regex.assign", "re.regex.swap"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::string s = "(a)(b)";
  std::basic_regex r(s.begin(), s.end());
  static_assert(std::is_same_v<decltype(r), std::regex>);
  std::regex t({'a', 'b', 'c'});
  if (t.mark_count() != 0)
    return 1;
  std::swap(r, t);
  if (t.mark_count() != 2)
    return 2;
  r = std::move(t);
  auto loc = r.getloc();
  t.assign(r);
  if (r.imbue(loc) != loc || r.mark_count() || t.mark_count() != 2)
    return 3;
  t = s;
  r = {'(', ')'};
  if (r.mark_count() != 1)
    return 4;
  return 42;
}
