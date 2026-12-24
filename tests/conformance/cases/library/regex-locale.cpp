/* cf-test
purpose = "Discard the program on imbue, preserve the captured locale and use named collating elements."
clauses = ["re.regex.locale", "re.regex.operations", "re.traits"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
#include <regex>
struct Punctuation : std::ctype<char> {
  char do_tolower(char c) const override { return c == '!' ? 'x' : c; }
};
int main() {
  std::regex r;
  if (std::regex_match("", r))
    return 1;
  r.assign("x", r.icase);
  auto old = r.getloc();
  std::locale changed(old, new Punctuation);
  auto saved = r;
  if (r.imbue(changed) != old || r.getloc() != changed)
    return 2;
  if (std::regex_match("x", r) || !std::regex_match("x", saved))
    return 3;
  r.assign("x[[.hyphen.]][[:digit:]]", r.icase);
  if (!std::regex_match("!-1", r) || std::regex_match("!", saved))
    return 4;
  if (r.imbue(old) != changed || r.mark_count())
    return 5;
  return 42;
}
