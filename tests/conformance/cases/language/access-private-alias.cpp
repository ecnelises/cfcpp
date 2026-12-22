/* cf-test
purpose = "A private type alias is visible in an out-of-class member parameter list."
clauses = ["class.access","class.mfct"]
mode = "run"
result = 42
*/
class X {
  using T = int;
  static int f(T);

public:
  static int read() { return f(42); }
};
int X::f(T n) { return n; }
int main() { return X::read(); }
