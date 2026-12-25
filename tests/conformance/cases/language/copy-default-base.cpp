/* cf-test
purpose = "A protected copy constructor with a trailing default is called in the derived class access context."
clauses = ["class.copy.ctor", "class.protected"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  Base() : n(1) {}
protected:
  Base(const Base& x, int value = 41) : n(x.n + value) {}
};
struct Child : Base {};
int main() {
  Child a;
  Child b = a;
  return b.n;
}
