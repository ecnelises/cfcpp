/* cf-test
purpose = "Require a derived object for access from a friend of the derived class."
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
  friend int read(const Base &b, D) { return b.x; } // cf-fail
};
int main() { return read(D{}, D{}); }
