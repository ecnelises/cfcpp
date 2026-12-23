/* cf-test
purpose = "Use the destination locale for localized print arguments."
clauses = ["ostream.formatted.print"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_print = 202207}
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
#include <ostream>
#include <sstream>
#include <print>
int main() {
  std::ostringstream s;
  s.imbue(local());
  std::print(s, "{:L} {:L}", 4200, false);
  return s.str() == "4.200 no" ? 42 : 1;
}
