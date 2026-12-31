/* cf-test
purpose = "Diagnose unqualified lookup failure inside the braced initializer."
clauses = ["dcl.type.decltype", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  typename decltype(t)::type n{missing(42)}; // cf-fail
  return n;
}
int main() { return f(Box{}); }
