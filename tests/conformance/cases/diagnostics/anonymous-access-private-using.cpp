/* cf-test
purpose = "Reject introduction of a private anonymous member by a derived class."
clauses = ["namespace.udecl", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {
private:
  union {
    int x;
    long y;
  };

public:
  Base() : x(42) {}
};
struct D : Base {
  using Base::x; // cf-fail
};
int main() { return 42; }
