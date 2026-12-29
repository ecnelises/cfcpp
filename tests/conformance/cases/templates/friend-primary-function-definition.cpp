/* cf-test
purpose = "Use a later static member in a defining friend."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> int f(T);
class X {
  template<class U> friend int f(U) { return n; }
  static constexpr int n = 42;
};
int main() { return f(1); }
