/* cf-test
purpose = "Search a wide string with case folding and format its captures."
clauses = ["re.alg.match", "re.results.form"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::wregex r(L"([a-z]+)\\s+([0-9]+)", std::regex::icase);
  std::wstring s = L"Abc 123";
  std::wsmatch m;
  if (!std::regex_match(s, m, r))
    return 1;
  if (m.format(L"$2 $1") != L"123 Abc")
    return 2;
  return 42;
}
