/* cf-test
purpose = "Qualify a constructor using a namespace and alias."
clauses = ["class.qual", "class.ctor"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  A();
  int n;
};
using B = A;
} // namespace N
N::B::A() : n(42) {}
int main() { return N::A{}.n; }
