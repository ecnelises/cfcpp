/* cf-test
purpose = "A public observer can read a private member initialized inside a class."
clauses = ["class.access.spec"]
mode = "run"
result = 42
*/
class X {
  int n = 42;

public:
  int get() const { return n; }
};
int main() {
  X x;
  return x.get();
}
