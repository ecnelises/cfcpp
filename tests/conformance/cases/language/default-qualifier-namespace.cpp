/* cf-test
purpose = "Resolve a hidden namespace in a member default."
clauses = ["dcl.fct.default", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace E {
constexpr int v = 42;
}
struct S {
  int f(int E = E::v) { return E; }
};
int main() { return S{}.f(); }
