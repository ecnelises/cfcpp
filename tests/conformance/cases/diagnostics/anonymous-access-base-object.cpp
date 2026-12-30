/* cf-test
purpose = "Reject protected access through a base object in the derived class."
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
  int read(Base &other) { return other.x; } // cf-fail
};
int main() {
  D d;
  return d.read(d);
}
