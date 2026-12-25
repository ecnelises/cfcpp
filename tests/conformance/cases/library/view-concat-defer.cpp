/* cf-test
purpose = "Do not obtain the next segment's input iterator until the current segment is exhausted."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
#include <sstream>
int main() {
  int a[]{10, 10};
  std::istringstream in("22 2");
  auto r = std::views::istream<int>(in);
  auto v = std::views::concat(a, r);
  auto i = v.begin();
  if (in.peek() != '2') return 1;
  int n = *i;
  ++i;
  if (in.peek() != '2') return 2;
  n += *i;
  ++i;
  return n + *i;
}
