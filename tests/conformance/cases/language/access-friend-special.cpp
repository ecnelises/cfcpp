/* cf-test
purpose = "An implicit derived constructor and destructor use the rights granted to their class."
clauses = ["class.friend","class.default.ctor","class.dtor"]
mode = "run"
result = 42
*/
class Base {
  friend struct D;
  Base() = default;
  ~Base() = default;

protected:
  int n = 42;
};
struct D : Base {
  int read() { return n; }
};
int main() {
  D d;
  return d.read();
}
