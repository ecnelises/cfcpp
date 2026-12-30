/* cf-test
purpose = "Reject a protected member pointer formed with the base class qualifier."
clauses = ["class.union.anon", "class.protected"]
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
struct D : Base {
  int f() {
    auto p = &Base::x; // cf-fail
    return this->*p;
  }
};
int main() { return D{}.f(); }
