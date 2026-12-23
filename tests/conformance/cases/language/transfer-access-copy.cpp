/* cf-test
purpose = "Copy a base through a protected copy constructor."
clauses = ["class.copy.ctor","class.protected"]
mode = "run"
result = 42
*/
struct Base {
  int n = 40;

protected:
  Base() = default;
  Base(const Base &b) : n(b.n + 2) {}
};
struct D : Base {};
int main() {
  D a;
  D b = a;
  return b.n;
}
