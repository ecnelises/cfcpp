/* cf-test
purpose = "Make each implicit parent available as an alias target"
clauses = ["namespace.def","namespace.alias"]
mode = "run"
result = 42
*/
namespace A::B {
int n = 42;
}
namespace P = A;
int main() { return P::B::n; }
