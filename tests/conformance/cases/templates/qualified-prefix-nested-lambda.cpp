/* cf-test
purpose = "Look up a type below a disambiguated class template-id for a lambda parameter."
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
template<class T> int f() {
  return [](T::template R<int>::type v) { return v.x; }({});
}
int main() { return f<X>(); }
