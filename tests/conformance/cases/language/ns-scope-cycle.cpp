/* cf-test
purpose = "Search each namespace only once in a cyclic set of using directives"
clauses = ["namespace.def","namespace.udir"]
mode = "run"
result = 42
*/
namespace A {}
namespace B {
using namespace A;
int n = 42;
} // namespace B
namespace A {
using namespace B;
}
int main() { return A::n; }
