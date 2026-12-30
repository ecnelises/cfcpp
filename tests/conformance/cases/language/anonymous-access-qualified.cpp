/* cf-test
purpose = "Refer to the injected member by its declaring class."
clauses = ["class.union.anon", "basic.lookup.qual"]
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
  int read(D &other) const { return Base::x; }
};
int main() {
  D d;
  return d.read(d);
}
