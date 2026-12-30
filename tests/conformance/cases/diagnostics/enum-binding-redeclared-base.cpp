/* cf-test
purpose = "Reject conflicting underlying types in one scope."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.base"
*/
enum E : short { v = 42 };
enum E : int; // cf-fail
int main() { return int(v); }
