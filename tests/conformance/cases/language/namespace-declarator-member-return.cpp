/* cf-test
purpose = "Resolve the member trailing return type in the enclosing namespace."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
using R = int;
struct C {
  R f();
};
} // namespace N
auto N::C::f() -> R { return 42; }
int main() { return N::C{}.f(); }
