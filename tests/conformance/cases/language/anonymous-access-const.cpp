/* cf-test
purpose = "Bind a reference to the inherited member of a const object."
clauses = ["class.union.anon", "dcl.init.ref"]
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
  const int &read() const { return x; }
};
int main() {
  const D d;
  return d.read();
}
