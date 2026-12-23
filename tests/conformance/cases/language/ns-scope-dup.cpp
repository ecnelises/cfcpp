/* cf-test
purpose = "Redeclare a namespace alias for the same namespace"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace A {
int n = 42;
}
namespace N = A;
namespace N = ::A;
int main() { return N::n; }
