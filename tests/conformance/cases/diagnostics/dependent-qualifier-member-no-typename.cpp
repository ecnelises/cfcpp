/* cf-test
purpose = "Preserve dependence through a member call even with a fixed result after substitution."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
struct W {
  Box mem;
  Box get() { return mem; }
};
template<class T> int f(T t) {
  decltype(t.get())::type n = 42; // cf-fail
  return n;
}
int main() { return f<W>(W{}); }
