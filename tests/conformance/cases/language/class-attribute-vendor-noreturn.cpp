/* cf-test
purpose = "A qualified attribute is distinct from the unqualified standard noreturn attribute."
clauses = ["class.pre", "dcl.attr.grammar"]
mode = "run"
result = 42
*/
struct [[vendor::noreturn]] X {};
int main() { return 42; }
