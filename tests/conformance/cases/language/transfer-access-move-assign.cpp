/* cf-test
purpose = "Implicit move assignment can call a protected base assignment operator."
clauses = ["class.copy.assign","class.protected"]
mode = "run"
result = 42
*/
struct Base {
  int n = 40;

protected:
  Base() = default;
  Base &operator=(Base &&b) {
    n = b.n + 2;
    b.n = 0;
    return *this;
  }
};
struct D : Base {};
int main() {
  D a, b;
  b = static_cast<D &&>(a);
  return b.n + a.n;
}
