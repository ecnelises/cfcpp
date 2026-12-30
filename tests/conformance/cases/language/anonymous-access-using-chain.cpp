/* cf-test
purpose = "Reintroduce an injected member through two successive using-declarations."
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
struct A : private Base {
protected:
  using Base::x;
};
struct D : A {
public:
  using A::x;
};
int main() { return D{}.x; }
