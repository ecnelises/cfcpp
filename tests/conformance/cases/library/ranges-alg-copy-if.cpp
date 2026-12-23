/* cf-test
purpose = "Project a member for filtering but copy the entire object."
clauses = ["alg.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct Item {
  int x;
};
int main() {
  Item a[] = {{40}, {5}, {2}};
  Item b[2]{};
  auto r =
      std::ranges::copy_if(a, b, [](int x) { return x % 2 == 0; }, &Item::x);
  return r.in == a + 3 && r.out == b + 2 ? b[0].x + b[1].x : 1;
}
