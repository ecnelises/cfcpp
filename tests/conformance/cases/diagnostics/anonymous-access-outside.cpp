/* cf-test
purpose = "Reject external access to a protected anonymous member."
clauses = ["class.union.anon", "class.access"]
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
int main() { return Base{}.x; } // cf-fail
