/* cf-test
purpose = "Keep the declaration reading when an inner type can introduce a parameter."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct A {
  int i;
};
struct B {
  A a;
};
struct C {
  B b;
};
template <class, class> constexpr bool same = false;
template <class T> constexpr bool same<T, T> = true;
int main() {
  int value = 3;
  C f(B(A(value)));
  static_assert(same<decltype(f), C(B (*)(A))>);
  return 42;
}
