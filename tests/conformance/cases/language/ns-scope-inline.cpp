/* cf-test
purpose = "Introduce an inline component within a nested namespace definition"
clauses = ["namespace.def","namespace.alias"]
mode = "run"
result = 42
*/
namespace A::inline B::C {
int n = 42;
}
namespace x = A::C;
int main() { return x::n; }
