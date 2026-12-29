/* cf-test
purpose = "Preserve a default supplied by a preceding namespace declaration."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
template<class T = int> int f(T);
class X {
  template<class T> friend int f(T);
  static constexpr int n = 42;
};
template<class U> int f(U) { return X::n; }
int main() { return f(1); }
