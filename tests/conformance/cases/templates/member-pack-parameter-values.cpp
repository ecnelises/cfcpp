/* cf-test
purpose = "Expand enclosing integral arguments when forming the declared type."
clauses = ["temp.variadic", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<int... I> struct A {
  using type = int;
};
template<int... R> struct X {
  template<int U, typename A<U, R...>::type N = 42> int f() { return N; }
};
int main() { return X<10, 11>{}.f<21>(); }
