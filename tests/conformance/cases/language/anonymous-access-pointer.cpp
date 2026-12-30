/* cf-test
purpose = "Read a protected member via a derived pointer in a static member function."
clauses = ["class.union.anon", "class.protected"]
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
  static int read(D *self) { return self->x; }
};
int main() {
  D d;
  return D::read(&d);
}
