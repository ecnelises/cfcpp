/* cf-test
purpose = "Respect the traversal direction of reverse iterators."
clauses = ["sort", "reverse.iterator"]
mode = "run"
result = 42
*/
#include <algorithm>
#include <iterator>
int main() {
  int a[111] = {};
  for (int i = 0; i < 111; ++i)
    a[i] = 49 * i % 111;
  auto it = std::ranges::sort(std::rbegin(a), std::rend(a));
  if (it != std::rend(a))
    return 1;
  for (int i = 0; i < 111; ++i)
    if (a[i] != 110 - i)
      return 2;
  return 42;
}
