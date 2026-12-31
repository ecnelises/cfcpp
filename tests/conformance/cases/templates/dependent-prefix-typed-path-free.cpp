/* cf-test
purpose = "Disambiguate both the qualifier and its member type in an unqualified namespace function parameter."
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
template<class T> int f(typename T::template R<int>::type v) { return v.x; }
int main() { return f<X>({}); }
