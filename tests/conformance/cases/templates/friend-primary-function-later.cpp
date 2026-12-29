/* cf-test
purpose = "Expose an earlier inline friend by a later declaration."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class X {
  template<class U> friend int f(U) { return n; }
  static constexpr int n = 42;
};
template<class T> int f(T);
int main() { return f(1); }
