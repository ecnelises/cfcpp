/* cf-test
purpose = "Transparent addition forwards an rvalue and preserves a reference result"
clauses = ["arithmetic.operations.plus"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  int n;
  constexpr int &operator+(int i) && {
    n += i;
    return n;
  }
};
int main() {
  X x{40};
  auto &r = std::plus<>{}(std::move(x), 2);
  return &r == &x.n ? r : 0;
}
