/* cf-test
purpose = "Preserve dependence when a local has a deduced type."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  auto u = t;
  decltype(u)::type n = 42; // cf-fail
  return n;
}
int main() { return f<Box>(Box{}); }
