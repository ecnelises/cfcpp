/* cf-test
purpose = "Look up case-sensitive and folded classes, collating names and numeric digits."
clauses = ["re.traits", "re.req"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::regex_traits<char> t;
  std::string s = "UpPeR";
  auto x = t.lookup_classname(s.begin(), s.end());
  auto y = t.lookup_classname(s.begin(), s.end(), true);
  if (t.isctype('a', x) || !t.isctype('A', x) || !t.isctype('b', y))
    return 1;
  s = "w";
  auto w = t.lookup_classname(s.begin(), s.end());
  if (!t.isctype('_', w) || !t.isctype('2', w) || t.isctype('!', w))
    return 2;
  s = "newline";
  if (t.lookup_collatename(s.begin(), s.end()) != "\n")
    return 3;
  if (t.transform(s.begin(), s.end()) != s)
    return 4;
  if (t.translate_nocase('Z') != 'z' || t.value('9', 8) != -1 ||
      t.value('F', 16) != 15)
    return 5;
  return 42;
}
