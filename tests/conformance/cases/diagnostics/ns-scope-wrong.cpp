/* cf-test
purpose = "An alias cannot be extended as a namespace"
clauses = ["namespace.alias"]
mode = "diagnose"
code = "E.namespace.conflict"
*/
namespace A {}
namespace B {
namespace C = A;
}
namespace B::C {} // cf-fail
int main() { return 0; }
