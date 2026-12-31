/* cf-test
purpose = "Require typename for a result that depends on the argument."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class U> U pick(U t) { return t; }
template<class T> int f(T t) {
  decltype(pick(t))::type n = 42; // cf-fail
  return n;
}
int main() { return f<Box>(Box{}); }
