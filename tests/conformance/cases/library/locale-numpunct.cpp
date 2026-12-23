/* cf-test
purpose = "Check the narrow punctuation and boolean names of the classic locale."
clauses = ["facet.numpunct.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  auto &f = std::use_facet<std::numpunct<char>>(std::locale::classic());
  return f.grouping().empty() && f.decimal_point() == '.' &&
                 f.thousands_sep() == ',' && f.truename() == "true" &&
                 f.falsename() == "false"
             ? 42
             : 1;
}
