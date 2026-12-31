/* cf-test
purpose = "Diagnose a missing typename after a cast to a dependent type."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  decltype(static_cast<T>(t))::type n = 42; // cf-fail
  return n;
}
int main() { return f<Box>(Box{}); }
