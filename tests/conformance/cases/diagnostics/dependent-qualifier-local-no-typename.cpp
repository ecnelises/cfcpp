/* cf-test
purpose = "Diagnose a dependent local used in an unmarked type."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  T u = t;
  decltype(u)::type n = 42; // cf-fail
  return n;
}
int main() { return f<Box>(Box{}); }
