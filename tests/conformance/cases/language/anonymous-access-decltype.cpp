/* cf-test
purpose = "Preserve a derived member type under unevaluated lookup."
clauses = ["namespace.udecl", "dcl.type.decltype"]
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
  using U = decltype(D::x);
};
int main() { return D::U(42); }
