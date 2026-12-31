/* cf-test
purpose = "Keep the operand of sizeof inside a constant template argument."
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
  int f(int(Holder<sizeof(A{1})>));
  static_assert(same_type<decltype(f), int(int (*)(Holder<sizeof(A{1})>))>);
  return 42;
}
