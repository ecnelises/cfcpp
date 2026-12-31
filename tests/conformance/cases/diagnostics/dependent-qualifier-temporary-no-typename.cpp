/* cf-test
purpose = "Require typename after a dependent temporary."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  decltype(T{})::type n = 42; // cf-fail
  return n;
}
int main() { return f<Box>(Box{}); }
