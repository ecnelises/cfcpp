/* cf-test
purpose = "Visit every element of the pattern between adjacent ranges."
clauses = ["range.join.with.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[][2]{{1, 2}, {3, 4}, {5, 6}};
  int p[]{7, 8};
  auto v = std::views::join_with(rows, p);
  long long n = 0;
  for (int x : v) n = 10 * n + x;
  return n == 1278347856LL ? 42 : 1;
}
