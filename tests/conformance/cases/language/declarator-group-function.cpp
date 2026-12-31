/* cf-test
purpose = "Keep the declaration when an empty argument list denotes a function type."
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
  B b(A());
  static_assert(same_type<decltype(b), B(A (*)())>);
  return 42;
}
