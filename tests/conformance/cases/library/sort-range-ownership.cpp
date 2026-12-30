/* cf-test
purpose = "Maintain ownership while dereferencing smart pointers in a projection."
clauses = ["sort", "unique.ptr"]
mode = "run"
result = 42
*/
#include <algorithm>
#include <memory>
int main() {
  std::unique_ptr<int> p[37];
  for (int i = 0; i < 37; ++i)
    p[i] = std::make_unique<int>(17 * i % 37);
  std::ranges::sort(p, {}, [](const std::unique_ptr<int> &x) { return *x; });
  for (int i = 0; i < 37; ++i)
    if (!p[i] || *p[i] != i)
      return 1;
  return 42;
}
