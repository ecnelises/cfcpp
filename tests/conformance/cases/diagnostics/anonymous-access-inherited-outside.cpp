/* cf-test
purpose = "Reject external access to a protected member inherited from a public base."
clauses = ["class.union.anon", "class.access.base"]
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
struct D : Base {};
int main() { return D{}.x; } // cf-fail
