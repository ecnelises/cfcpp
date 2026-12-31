/* cf-test
purpose = "Require typename even with an explicit template disambiguator."
clauses = ["temp.dep.type", "temp.names"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  decltype(t)::template Rebind<int> n = 42; // cf-fail
  return n;
}
int main() { return f<Box>(Box{}); }
