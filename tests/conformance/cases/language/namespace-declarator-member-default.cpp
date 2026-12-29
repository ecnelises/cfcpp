/* cf-test
purpose = "Find a namespace constant in a member default argument."
clauses = ["basic.lookup.unqual", "dcl.fct.default"]
mode = "run"
result = 42
*/
namespace N {
constexpr int n = 42;
struct C {
  int f(int);
};
} // namespace N
int N::C::f(int x = n) { return x; }
int main() { return N::C{}.f(); }
