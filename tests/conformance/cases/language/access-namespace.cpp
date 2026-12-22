/* cf-test
purpose = "An unqualified friend class is introduced in the innermost namespace."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace ns {
class X {
  int n = 42;
  friend class F;
};
class F {
public:
  static int test(X x) { return x.n; }
};
} // namespace ns
int main() { return ns::F::test(ns::X{}); }
