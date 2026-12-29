/* cf-test
purpose = "Find an enclosing namespace constant in a static member definition."
clauses = ["basic.scope.namespace", "basic.scope.class"]
mode = "run"
result = 42
*/
namespace N {
constexpr int x = 42;
struct C {
  static int y;
};
} // namespace N
int N::C::y = x;
int main() { return N::C::y; }
