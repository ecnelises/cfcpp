/* cf-test
purpose = "Use the source stride when zero or one element is selected."
clauses = ["mdspan.sub.map.common", "mdspan.sub.overview"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  int data[3]{};
  mdspan x(data);
  auto single = submdspan(x, extent_slice{1, 1, 0});
  auto empty = submdspan(x, extent_slice{2, 0, 0});
  if (single.stride(0) != 1 || empty.stride(0) != 1)
    return false;
  single[0] = 42;
  return empty.data_handle() == data + 2 && data[1] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
