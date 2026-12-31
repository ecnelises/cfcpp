/* cf-test
purpose = "Preserve nested function parameters through adjustment."
clauses = ["dcl.ambig.res", "dcl.fct"]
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

template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  C c(B(A()));
  static_assert(same_type<decltype(c), C(B (*)(A (*)()))>);
  return 42;
}
