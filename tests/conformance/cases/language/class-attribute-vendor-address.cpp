/* cf-test
purpose = "Do not treat a vendor-qualified name as a standard member attribute."
clauses = ["class.pre", "dcl.attr.grammar"]
mode = "run"
result = 42
*/
struct [[vendor::no_unique_address]] X {};
int main() { return 42; }
