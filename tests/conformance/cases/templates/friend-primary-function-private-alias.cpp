/* cf-test
purpose = "Resolve a private type alias in the friend declaration."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class X {
  using I = int;
  template<class T> friend int f(I, T);
  static constexpr int n = 42;
};
template<class T> int f(int, T) { return X::n; }
int main() { return f(5, 1); }
