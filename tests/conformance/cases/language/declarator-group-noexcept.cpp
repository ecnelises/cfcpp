/* cf-test
purpose = "Keep a braced expression in the exception specification of a function parameter."
clauses = ["dcl.ambig.res"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
struct B {
  A a;
};
struct C {
  B b;
};
template<int> struct Holder {};
template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int f(int(int) noexcept(sizeof(A{1}) > 0));
  static_assert(same_type<decltype(f), int(int (*)(int) noexcept)>);
  return 42;
}
