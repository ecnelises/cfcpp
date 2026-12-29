/* cf-test
purpose = "Specialize a static member template for friendship."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct F {
  template<class T> static int f(T);
};
class X {
  friend int F::f<int>(int);
  static constexpr int x = 42;
};
template<class T> int F::f(T) { return X::x; }
int main() { return F::f(5); }
