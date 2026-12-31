/* cf-test
purpose = "Keep the type-id reading in sizeof without an extra pair of parentheses."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.sema"
*/
struct F {};
int main() { return sizeof(F()); } // cf-fail
