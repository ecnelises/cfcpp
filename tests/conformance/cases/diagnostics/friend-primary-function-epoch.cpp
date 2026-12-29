/* cf-test
purpose = "A namespace definition after the template cannot satisfy ordinary lookup."
clauses = ["basic.lookup.argdep", "temp.dep.candidate"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct X {
  template<class T> friend int f(T);
};
template<class T> int g(T v) {
  return f(v); // cf-fail
}
template<class T> int f(T) { return 42; }
int main() { return g(1); }
