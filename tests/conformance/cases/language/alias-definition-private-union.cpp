/* cf-test
purpose = "Use a private alias to initialize a union member in a constructor."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
class C {
  using U = union {
    int x;
    long y;
  };
  U u;

public:
  C() : u{42} {}
  int get() { return u.x; }
};
int main() { return C{}.get(); }
