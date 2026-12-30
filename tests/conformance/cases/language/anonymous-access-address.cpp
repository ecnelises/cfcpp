/* cf-test
purpose = "Take the address after projecting the active member."
clauses = ["class.union.anon", "expr.unary.op"]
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
  int read(D &other) const { return *(&other.x); }
};
int main() {
  D d;
  return d.read(d);
}
