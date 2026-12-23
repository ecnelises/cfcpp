/* cf-test
purpose = "Assign through the protected operator of a direct base."
clauses = ["class.copy.assign","class.protected"]
mode = "run"
result = 42
*/
struct Base {
  int n = 40;

protected:
  Base() = default;
  Base &operator=(const Base &b) {
    n = b.n + 2;
    return *this;
  }
};
struct D : Base {};
int main() {
  D a, b;
  b = a;
  return b.n;
}
