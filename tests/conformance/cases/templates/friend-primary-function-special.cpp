/* cf-test
purpose = "Apply the grant to an explicit specialization."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
class X {
  template<class T> friend int f(T);
  static constexpr int n = 42;
};
template<class T> int f(T) { return 1; }
template<> int f(int) { return X::n; }
int main() { return f(1); }
