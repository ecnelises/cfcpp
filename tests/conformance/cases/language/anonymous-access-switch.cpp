/* cf-test
purpose = "Assign to another anonymous union member and read it back."
clauses = ["class.union.anon", "class.union"]
mode = "run"
result = 42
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
    y = 41;
    return y + 1;
  }
};
int main() { return D{}.f(); }
