/* cf-test
purpose = "Keep the vendor-qualified name independent of the standard attribute."
clauses = ["dcl.attr.indet", "dcl.attr.grammar"]
mode = "run"
result = 42
years = [26]
*/
struct [[vendor::indeterminate]] X {};
int main() { return 42; }
