/* cf-test
purpose = "Combine numeric facets by category including a derived punctuation facet."
clauses = ["locale.category","locale.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct P : std::numpunct<char> {
  char do_decimal_point() const override { return ','; }
  std::string do_truename() const override { return "yes"; }
};
int main() {
  std::locale a;
  std::locale b(a, new P);
  std::locale c(a, b, std::locale::numeric);
  auto &f = std::use_facet<std::numpunct<char>>(c);
  return f.decimal_point() == ',' && f.truename() == "yes" &&
                 std::use_facet<std::numpunct<char>>(a).decimal_point() == '.'
             ? 42
             : 0;
}
