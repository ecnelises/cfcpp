/* cf-test
purpose = "Use the first grantor inside the definition from another class."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
class X {
  template<class T> friend int f(T);
  static constexpr int v = 42;
};
struct Y {
  template<class U> friend int f(U) { return X::v; }
};
int main() { return f(X{}); }
