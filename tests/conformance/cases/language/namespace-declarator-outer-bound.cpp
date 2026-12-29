/* cf-test
purpose = "Use a namespace constant in an out-of-class array definition."
clauses = ["basic.scope.namespace", "dcl.array"]
mode = "run"
result = 42
*/
namespace N {
constexpr int n = 2;
struct C {
  static int a[2];
};
} // namespace N
int N::C::a[n] = {40, 2};
int main() { return N::C::a[0] + N::C::a[1]; }
