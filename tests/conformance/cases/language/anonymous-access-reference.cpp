/* cf-test
purpose = "Pass the active member as a reference argument."
clauses = ["class.union.anon", "dcl.init.ref"]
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
  int read(D &other) const { return value(x); }
};
int main() {
  D d;
  return d.read(d);
}
