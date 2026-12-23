/* cf-test
purpose = "Access private state through an out-of-class conversion definition."
clauses = ["class.conv.fct","class.access"]
mode = "run"
result = 42
*/
class A {
  int n;

public:
  A(int n) : n(n) {}
  operator int() const;
};
A::operator int() const { return n; }
int main() { return A(42); }
