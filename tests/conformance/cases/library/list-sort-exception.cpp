/* cf-test
purpose = "Keep iterators and elements after a sorting comparison throws."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{6, 12, 4, 20};
  auto first = l.begin();
  int n = 0;
  try {
    l.sort([&](int a, int b) {
      if (++n == 3)
        throw 1;
      return a < b;
    });
  } catch (int) {
    if (*first != 6)
      return 0;
    int sum = 0;
    for (int x : l)
      sum += x;
    return sum;
  }
  return 1;
}
