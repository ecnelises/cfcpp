/* cf-test
purpose = "A derived default constructor can initialize a protected base."
clauses = ["class.default.ctor", "class.access.base"]
mode = "run"
result = 42
*/
class B {
protected:
  B() {}

public:
  int n = 42;
  B(int) {}
};
struct D : B {
  using B::B;
};
D get() { return {}; }
int main() { return get().n; }
