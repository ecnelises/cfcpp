/* cf-test
purpose = "Diagnose a missing typename after inspecting the type of a dependent parameter."
clauses = ["temp.dep.type", "temp.res"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  decltype(t)::type n = 42; // cf-fail
  return n;
}
int main() { return f<Box>(Box{}); }
