/* cf-test
purpose = "A non-default-constructible projection makes both tuple transform views non-default-constructible."
clauses = ["range.zip.transform.view", "range.adjacent.transform.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
using namespace std;
struct Plus {
  int base;
  Plus() = delete;
  explicit Plus(int n) : base(n) {}
  int operator()(int a, int b) const { return base + a + b; }
};
using V = ranges::empty_view<int>;
static_assert(!default_initializable<ranges::zip_transform_view<Plus, V, V>>);
static_assert(!default_initializable<ranges::adjacent_transform_view<V, Plus, 2>>);
int main() {
  int values[]{10, 9};
  auto w = views::pairwise_transform(values, Plus{2});
  auto z = views::zip_transform(Plus{1}, values, values);
  return w[0] + z[0];
}
