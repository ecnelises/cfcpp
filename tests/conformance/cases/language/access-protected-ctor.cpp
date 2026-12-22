/* cf-test
purpose = "A derived class can explicitly initialize a protected base constructor."
clauses = ["class.protected","class.base.init"]
mode = "run"
result = 42
*/
class Base {
protected:
  Base(int n) : value(n) {}
  int value;
};
struct D : Base {
  D() : Base(42) {}
  int read() { return value; }
};
int main() {
  D d;
  return d.read();
}
