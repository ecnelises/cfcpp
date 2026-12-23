/* cf-test
purpose = "Count the full localized field after truncating the write."
clauses = ["format.functions","format.string.std"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
#include <locale>
#include <string>
struct Punct : std::numpunct<char> {
  char do_thousands_sep() const override { return '.'; }
  char do_decimal_point() const override { return ','; }
  std::string do_grouping() const override { return "\3\2"; }
  std::string do_truename() const override { return "yes"; }
  std::string do_falsename() const override { return "no"; }
};
std::locale local() { return std::locale(std::locale::classic(), new Punct); }
int main() {
  char b[8]{};
  auto r = std::format_to_n(b, 3, local(), "{:L}", 4200);
  return r.out == b + 3 && r.size == 5 && std::string(b) == "4.2" ? 42 : 1;
}
