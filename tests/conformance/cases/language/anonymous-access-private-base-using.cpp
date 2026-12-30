/* cf-test
purpose = "Read an injected member made public across a private base."
clauses = ["namespace.udecl", "class.access.base"]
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
struct D : private Base {
public:
  using Base::x;
};
int main() {
  D d;
  return d.x;
}
