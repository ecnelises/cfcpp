/* cf-test
purpose = "Use ADL before the namespace definition becomes visible."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct X {
  template<class T> friend int f(T);
};
int main() { return f(X{}); }
template<class T> int f(T) { return 42; }
