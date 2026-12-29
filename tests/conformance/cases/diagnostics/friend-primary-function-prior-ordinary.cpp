/* cf-test
purpose = "Do not move an intervening declaration ahead of ordinary lookup."
clauses = ["basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct X {
  template<class U> friend int f(U) { return 42; }
};
template<class T> int g(T x) {
  return f(x); // cf-fail
}
template<class U> int f(U);
int main() { return g(2); }
