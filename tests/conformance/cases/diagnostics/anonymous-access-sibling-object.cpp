/* cf-test
purpose = "Reject protected access through an object of a sibling class."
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
struct S : Base {};
struct D : Base {
  int read(S s) { return s.x; } // cf-fail
};
int main() { return D{}.read(S{}); }
