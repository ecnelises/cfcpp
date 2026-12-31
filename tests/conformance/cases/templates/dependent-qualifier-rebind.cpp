/* cf-test
purpose = "Disambiguate both a dependent member template and its result type."
clauses = ["temp.dep.type", "temp.names"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  typename decltype(t)::template Rebind<int> n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
