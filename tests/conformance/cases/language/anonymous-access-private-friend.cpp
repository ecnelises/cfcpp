/* cf-test
purpose = "Access a private union member from a friend of the enclosing class."
clauses = ["class.union.anon", "class.friend"]
mode = "run"
result = 42
*/
struct Base {
private:
  union {
    int x;
    long y;
  };
  friend int read(Base &b) { return b.x; }

public:
  Base() : x(42) {}
};
int main() {
  Base b;
  return read(b);
}
