/* cf-test
purpose = "Use an inherited injected name with an implicit object."
clauses = ["class.union.anon", "class.protected"]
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
  int read(D &other) const { return x; }
};
int main() {
  D d;
  return d.read(d);
}
