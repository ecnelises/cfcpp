/* cf-test
purpose = "Write through a two-dimensional view during constant evaluation."
clauses = ["mdspan.mdspan.members", "mdspan.mdspan.cons", "expr.sub"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
using namespace std;
using View = mdspan<int, extents<int, 2, dynamic_extent>>;
constexpr int check() {
  int a[6]{};
  View v(a, 3);
  v[0, 1] = 20;
  v[1, 2] = 22;
  return a[1] + a[5];
}
static_assert(check() == 42);
int main() { return check(); }
