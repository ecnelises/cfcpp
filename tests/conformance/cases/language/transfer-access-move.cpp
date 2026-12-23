/* cf-test
purpose = "The implicit move constructor can call a protected base move constructor."
clauses = ["class.copy.ctor","class.protected"]
mode = "run"
result = 42
*/
struct Base {
  int n = 40;

protected:
  Base() = default;
  Base(Base &&b) : n(b.n + 2) { b.n = 0; }
};
struct D : Base {};
int main() {
  D a;
  D b = static_cast<D &&>(a);
  return a.n + b.n;
}
