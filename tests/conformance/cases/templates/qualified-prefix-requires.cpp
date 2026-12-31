/* cf-test
purpose = "A local parameter of a requires-expression may use a disambiguated dependent type."
clauses = ["temp.res", "temp.names"]
mode = "run"
result = 42
*/
struct Val {
  int x = 42;
};
struct X {
  using type = Val;
  template<class T> struct R : Val {
    using type = Val;
  };
  template<class T> using A = Val;
};
template<class T>
concept C = requires(T::template A<int> v) { v.x; };
int main() { return C<X> ? 42 : 1; }
