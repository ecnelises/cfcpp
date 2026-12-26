/* cf-test
purpose = "Exercise C++26 execution policies with iterator and range overloads and input positions returned by for_each."
clauses = ["algorithms.parallel.overloads", "alg.foreach"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_parallel_algorithm = 202506}
*/
#include <algorithm>
#include <array>
#include <execution>
#include <memory>
using namespace std;
int main() {
  int a[]{4, 42, 3};
  int b[]{3, 4, 42};
  auto p = execution::par;
  if (*ranges::find_if(p, a, [](int x) { return x > 41; }) != 42)
    return 1;
  if (!ranges::any_of(p, a, a + 3, [](int x) { return x == 4; }))
    return 2;
  if (ranges::min(p, a) != 3)
    return 3;
  if (ranges::sort(p, a) != a + 3)
    return 4;
  if (!ranges::equal(p, a, b))
    return 5;
  if (ranges::for_each(p, a, [](int &x) { x += 1; }) != a + 3)
    return 6;
  if (ranges::for_each_n(p, a, 2, [](int &x) { x -= 1; }) != a + 2)
    return 7;
  if (ranges::rotate(p, a, a + 2).begin() != a + 1)
    return 8;
  return a[0] - 1;
}
