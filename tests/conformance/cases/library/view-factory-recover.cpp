/* cf-test
purpose = "Recover a wrapper by assigning again after element construction throws"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct T {
  int n;
  T(int v) : n(v) {}
  T(const T &t) : n(t.n) {
    if (n == 0)
      throw 3;
  }
  T &operator=(const T &) = delete;
};
int main() {
  r::single_view<T> a(std::in_place, 42), b(std::in_place, 1),
      bad(std::in_place, 0);
  try {
    b = bad;
    return 1;
  } catch (int n) {
    if (n != 3)
      return 2;
  }
  b = a;
  return b.front().n;
}
