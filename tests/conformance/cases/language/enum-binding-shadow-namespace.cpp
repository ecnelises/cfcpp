/* cf-test
purpose = "Introduce a new fixed enumeration in a nested namespace."
clauses = ["dcl.enum", "basic.scope.namespace"]
mode = "run"
result = 42
*/
enum E : int { v = 1 };
namespace N {
enum E : short;
}
enum N::E : short { v = 42 };
int main() { return N::v; }
