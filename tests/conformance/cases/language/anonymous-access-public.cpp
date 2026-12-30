/* cf-test
purpose = "Read a public injected name outside the class hierarchy."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
struct Base {
public:
  union {
    int x;
    long y;
  };

public:
  Base() : x(42) {}
};
struct D : Base {};
int main() { return D{}.x; }
