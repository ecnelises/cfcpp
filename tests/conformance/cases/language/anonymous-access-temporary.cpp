/* cf-test
purpose = "Read the active member of a temporary through a derived expression."
clauses = ["class.union.anon", "expr.ref"]
mode = "run"
result = 42
*/
struct Base {
protected:
  union {
    int x;
    long y;
  };

public:
  Base() : x(42) {}
};
int value(const int &x) { return x; }
struct D : Base {
  int read(D &other) const { return (D{}).x; }
};
int main() {
  D d;
  return d.read(d);
}
