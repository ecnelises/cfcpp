/* cf-test
purpose = "Reject a variable with thread storage duration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { [[indeterminate]] thread_local int n; } // cf-fail
