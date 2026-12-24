/* cf-test
purpose = "Use the wide ctype and collation facets in the classic locale."
clauses = ["re.traits"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::regex_traits<wchar_t> t;
  std::wstring a = L"space";
  if (!t.isctype(L'\t', t.lookup_classname(a.begin(), a.end())))
    return 1;
  if (t.lookup_collatename(a.begin(), a.end()) != L" ")
    return 2;
  if (!t.transform_primary(a.begin(), a.end()).empty())
    return 3;
  return t.value(L'2', 10) + 40;
}
