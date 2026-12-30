/* cf-test
purpose = "Check protected access for an unevaluated member without an object."
clauses = ["namespace.udecl", "expr.sizeof"]
mode = "diagnose"
code = "E.member.access"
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
int main() { return sizeof(Base::x) ? 42 : 0; } // cf-fail
