/* cf-test
purpose = "Rebind the enclosing pack in an out-of-class member template definition."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... T> struct V {
  using type = int;
};
template<class... R> struct X {
  template<class U, typename V<U, R...>::type N = 42> int f();
};
template<class... R>
template<class U, typename V<U, R...>::type N>
int X<R...>::f() {
  return N;
}
int main() { return X<long>{}.f<int>(); }
