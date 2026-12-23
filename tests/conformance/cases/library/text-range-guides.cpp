/* cf-test
purpose = "Deduce string specializations from a view, an iterator pair and a tagged range."
clauses = ["string.cons","over.match.class.deduct"]
mode = "run"
result = 42
hosted = true
reference_requires = { __cpp_lib_containers_ranges = 202202 }
years = [23,26]
*/
#include <string>
int main() {
  std::string_view v = "abc";
  std::basic_string s(v);
  std::basic_string a(s.begin(), s.end());
  std::basic_string b(std::from_range, a);
  return a == "abc" && b == "abc" ? 42 : 1;
}
