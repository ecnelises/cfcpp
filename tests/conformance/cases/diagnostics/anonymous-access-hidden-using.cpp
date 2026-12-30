/* cf-test
purpose = "Enforce a private using-declaration that hides a public field."
clauses = ["namespace.udecl", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {
public:
  union {
    int x;
    long y;
  };

public:
  Base() : x(42) {}
};
struct D : Base {
private:
  using Base::x;
};
int main() { return D{}.x; } // cf-fail
