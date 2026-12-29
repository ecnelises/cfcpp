/* cf-test
purpose = "Bind matching constrained template heads."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
template<class T>
concept C = sizeof(T) == 4;
class X {
  template<C T> friend int f(T);
  static constexpr int n = 42;
};
template<C T> int f(T) { return X::n; }
int main() { return f(2); }
