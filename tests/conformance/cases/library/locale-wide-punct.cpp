/* cf-test
purpose = "Check wide punctuation, names and grouping in the classic locale."
clauses = ["facet.numpunct.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  auto &f = std::use_facet<std::numpunct<wchar_t>>(std::locale::classic());
  return f.grouping().empty() && f.decimal_point() == L'.' &&
                 f.thousands_sep() == L',' && f.truename() == L"true" &&
                 f.falsename() == L"false"
             ? 42
             : 1;
}
