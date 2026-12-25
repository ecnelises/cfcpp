/* cf-test
purpose = "Pin template [:r:] splices to the reflected function template overload instead of re-resolving the whole overload set."
clauses = ["basic.splice", "meta.reflection.substitute"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

template <class T> constexpr T pick(T x) { return x + 10; }
constexpr auto r_pick = ^^pick;

template <class T> constexpr T pick(T x, int y) { return x + y; }
constexpr int pick(int x) { return x + 100; }

struct Holder {
  int base = 30;
  template <class T> constexpr T add(T x) const { return base + x; }
};

int main() {
  constexpr int a = template [:r_pick:]<int>(32);
  Holder h{};
  constexpr Holder ch{};
  int b = h.template [:^^Holder::add:]<int>(12);
  if (a != 42 || b != 42)
    return 1;
  return ch.template [:^^Holder::add:]<int>(12);
}
