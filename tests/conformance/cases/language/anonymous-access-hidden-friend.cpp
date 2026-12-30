/* cf-test
purpose = "Read a protected member from a friend of the derived class."
clauses = ["class.union.anon", "class.friend"]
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
struct D : Base {
  friend int read(const D &d) { return d.x; }
};
int main() { return read(D{}); }
