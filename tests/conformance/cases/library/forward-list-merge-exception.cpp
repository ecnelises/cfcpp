/* cf-test
purpose = "Account for each value across both lists after a merge comparison throws."
clauses = ["forward.list.ops"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.ops"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> a{2, 14}, b{1, 25};
  int n = 0;
  try {
    a.merge(b, [&](int x, int y) {
      if (++n == 2)
        throw 1;
      return x < y;
    });
  } catch (int) {
    int s = 0;
    for (auto x : a)
      s += x;
    for (auto y : b)
      s += y;
    return s;
  }
  return 1;
}
