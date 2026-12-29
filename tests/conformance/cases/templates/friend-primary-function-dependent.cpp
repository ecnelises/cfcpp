/* cf-test
purpose = "Find the namespace definition by ADL at instantiation."
clauses = ["basic.lookup.argdep", "temp.dep.candidate"]
mode = "run"
result = 42
*/
struct X {
  template<class T> friend int f(T);
};
template<class T> int g(T v) { return f(v); }
template<class T> int f(T) { return 42; }
int main() { return g(X{}); }
