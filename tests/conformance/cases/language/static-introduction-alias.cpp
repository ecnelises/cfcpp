/* cf-test
purpose = "Keep the naming class after resolving a type alias."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct B {
protected:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : private B {
public:
  using B::f;
};
using S = Top;
int main() { return S::f(41); }
