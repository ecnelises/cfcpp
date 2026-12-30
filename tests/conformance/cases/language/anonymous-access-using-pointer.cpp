/* cf-test
purpose = "Form and apply a member pointer to a reintroduced field."
clauses = ["namespace.udecl", "expr.mptr.oper"]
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
  using Base::x;
};
int main() {
  D d;
  auto p = &D::x;
  return d.*p;
}
