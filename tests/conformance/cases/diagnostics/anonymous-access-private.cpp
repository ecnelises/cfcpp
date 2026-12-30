/* cf-test
purpose = "Reject access to an inherited private union member."
clauses = ["class.union.anon", "class.access"]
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
  int read() { return x; } // cf-fail
};
int main() { return D{}.read(); }
