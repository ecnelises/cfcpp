/* cf-test
purpose = "An explicit specialization name selects a target in the current class template"
clauses = ["class.base.init","temp.param"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n;
  constexpr A(T x) : n(x) {}
  constexpr A() : A<T>{42} {}
};
int main() { return A<int>{}.n; }
