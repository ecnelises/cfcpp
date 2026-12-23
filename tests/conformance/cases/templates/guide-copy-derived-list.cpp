/* cf-test
purpose = "Skip list-constructor deduction for a single derived specialization."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>

#include <initializer_list>
template <class T> struct A {
  int n;
  A(int x) : n(x) {}
  A(std::initializer_list<T>) : n(1) {}
};
struct Derived : A<int> {
  Derived() : A(42) {}
};
int main() {
  Derived d;
  A a{d};
  static_assert(std::is_same_v<decltype(a), A<int>>);
  return a.n;
}
