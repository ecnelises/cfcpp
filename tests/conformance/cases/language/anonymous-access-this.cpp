/* cf-test
purpose = "Read the active member through this."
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
  int read(D &other) const { return this->x; }
};
int main() {
  D d;
  return d.read(d);
}
