/* cf-test
purpose = "Resolve a parameter array bound inside the target namespace."
clauses = ["basic.scope.namespace", "dcl.array"]
mode = "run"
result = 42
*/
namespace N {
constexpr int count = 2;
int f(int (&)[2]);
} // namespace N
int N::f(int (&a)[count]) { return a[0] + a[1]; }
int main() {
  int a[2] = {40, 2};
  return N::f(a);
}
