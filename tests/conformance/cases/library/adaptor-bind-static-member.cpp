/* cf-test
purpose = "A member function pointer constant can bind to a live object"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct X {
  int n;
  constexpr int add(int k) const { return n + k; }
};
int main() {
  X x{40};
  auto f = std::bind_front<&X::add>(&x);
  return f(2);
}
