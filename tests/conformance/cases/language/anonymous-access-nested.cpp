/* cf-test
purpose = "Access a protected member from a nested class of the derived class."
clauses = ["class.union.anon", "class.nest"]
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
  struct N {
    int get(const D &d) { return d.x; }
  };
};
int main() { return D::N{}.get(D{}); }
