/* cf-test
purpose = "Read two private constants without an associated argument."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X {
  template<class T> friend int f(T);
  static constexpr int n = 40;
};
class Y {
  template<class T> friend int f(T);
  static constexpr int n = 2;
};
template<class T> int f(T) { return X::n + Y::n; }
int main() { return f(1); }
