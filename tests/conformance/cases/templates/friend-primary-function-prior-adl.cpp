/* cf-test
purpose = "Keep a formerly hidden definition discoverable by dependent ADL."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct X {
  template<class U> friend int f(U) { return 42; }
};
template<class T> int g(T x) { return f(x); }
template<class U> int f(U);
int main() { return g(X{}); }
