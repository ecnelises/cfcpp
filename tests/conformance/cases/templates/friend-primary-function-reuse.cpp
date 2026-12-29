/* cf-test
purpose = "Reuse a specialization across the namespace definition."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
class X {
  template<class T> friend int f(T);
  static constexpr int n = 42;
};
int before() { return f(X{}); }
template<class U> int f(U) { return X::n; }
int main() { return before() + f(X{}) - 42; }
