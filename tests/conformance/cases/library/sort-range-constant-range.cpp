/* cf-test
purpose = "Sort only the requested part of an array during constant evaluation."
clauses = ["sort", "expr.const"]
mode = "run"
result = 42
*/
#include <algorithm>
constexpr bool test() {
  int data[] = {8, 6, -4, 7, 7, 0, 3, 9};
  std::sort(data + 1, data + 7);
  int expect[] = {8, -4, 0, 3, 6, 7, 7, 9};
  for (int i = 0; i < 8; ++i)
    if (data[i] != expect[i])
      return false;
  return true;
}
static_assert(test());
int main() { return test() ? 42 : 1; }
