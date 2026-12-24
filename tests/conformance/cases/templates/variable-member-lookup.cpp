/* cf-test
purpose = "Resolve private class constants in a variable template initializer"
clauses = ["temp.static", "temp.inst"]
mode = "run"
result = 42
*/
namespace NS {
struct X {
  int n;
};
} // namespace NS
class A {
  static constexpr int k = 38;
  template <class T> static constexpr int value = k + sizeof(T);

public:
  static constexpr int f() { return value<NS::X>; }
};
int main() { return A::f(); }
