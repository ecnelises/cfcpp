/* cf-test
purpose = "A move-only unary projection can be stored by value."
clauses = ["range.zip.transform.view", "range.zip.transform.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;
struct Twice {
  constexpr Twice() = default;
  Twice(Twice &&) = default;
  Twice(const Twice &) = delete;
  int operator()(int n) const { return n * 2; }
};
int main() {
  int a[]{21};
  const auto z = views::zip_transform(Twice{}, a);
  return z.front();
}
