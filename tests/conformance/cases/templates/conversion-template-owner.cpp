/* cf-test
purpose = "Retain enclosing class template bindings in a constrained conversion"
clauses = ["temp.deduct.conv","temp.mem.func"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
template <class T> struct X {
  T p;
  template <class U>
    requires std::convertible_to<T, U>
  operator U() const & {
    return p;
  }
};
int main() {
  int i = 42;
  X<int *> x{&i};
  const int *p = x;
  return *p;
}
