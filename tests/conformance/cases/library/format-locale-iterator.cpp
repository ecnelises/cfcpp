/* cf-test
purpose = "Return the advanced output iterator from localized format_to."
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
  auto e = std::format_to(b, local(), "{:L}", 4200);
  return e == b + 5 && std::string(b) == "4.200" ? 42 : 1;
}
