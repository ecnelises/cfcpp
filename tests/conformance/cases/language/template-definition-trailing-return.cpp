/* cf-test
purpose = "Find a type alias in an out-of-class trailing return type."
clauses = ["temp.mem.func","basic.scope.class"]
mode = "run"
result = 42
*/
template <class T> struct X {
  using I = T;
  auto f() -> I;
};
template <class U> auto X<U>::f() -> I { return 42; }
int main() { return X<int>().f(); }
