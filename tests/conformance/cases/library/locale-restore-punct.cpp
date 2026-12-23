/* cf-test
purpose = "Combine a named facet into a customized numeric locale."
clauses = ["locale.members","facet.numpunct.members"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct P : std::numpunct<char> {
  char do_decimal_point() const override { return ','; }
};
int main() {
  std::locale l(std::locale::classic(), new P);
  auto c = l.combine<std::numpunct<char>>(std::locale::classic());
  return std::use_facet<std::numpunct<char>>(c).decimal_point() == '.' ? 42 : 0;
}
