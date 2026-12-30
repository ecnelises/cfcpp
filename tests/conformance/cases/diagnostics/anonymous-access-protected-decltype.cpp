/* cf-test
purpose = "Check protected access when naming the member in decltype."
clauses = ["namespace.udecl", "dcl.type.decltype"]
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
using U = decltype(Base::x); // cf-fail
int main() { return U(42); }
