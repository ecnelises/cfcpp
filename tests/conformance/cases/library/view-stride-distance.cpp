/* cf-test
purpose = "Check distances, jumps and ordering across a short final stride in constant evaluation."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
constexpr int check() {
  int data[]{1, 2, 3, 4, 5, 6, 7, 8};
  auto v = data | std::views::stride(3);
  auto a = v.begin(), b = v.end();
  if (v.stride() != 3 || v.size() != 3 || b - a != 3 || a - b != -3) return 1;
  if (a + 3 != b || *(2 + a) != 7 || !(a < b) || !(a <= a)) return 2;
  b -= 2;
  if (*b != 4 || b - a != 1 || (a <=> b) >= 0) return 3;
  b += 2;
  if (b != v.end() || b[-1] != 7) return 4;
  auto x = b--;
  return x == v.end() && *b == 7 && b.base() == data + 6 ? 42 : 5;
}
static_assert(check() == 42);
int main() { return check(); }
