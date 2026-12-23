/* cf-test
purpose = "Take substrings of a view as an assignment source and append a view suffix."
clauses = ["string.append","string.assign","string.starts.with","string.ends.with","string.contains"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <string>
int main() {
  std::string_view v = "hello";
  std::string s(v, 1, 2);
  s.append(v, 2);
  s.assign(v, 0, 3);
  s += v.substr(3);
  return s.compare(v) == 0 && s.starts_with("he") && s.ends_with('o') &&
                 s.contains("ell")
             ? 42
             : 1;
}
