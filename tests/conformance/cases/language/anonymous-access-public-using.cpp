/* cf-test
purpose = "Expose a protected anonymous member by a public using-declaration."
clauses = ["namespace.udecl", "class.union.anon"]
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
  return d.x;
}
