/* cf-test
purpose = "Complete a previously requested body after the class closes."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> int f(T);
int before() { return f(5); }
class X {
  template<class U> friend int f(U) { return n; }
  static constexpr int n = 42;
};
int main() { return before(); }
