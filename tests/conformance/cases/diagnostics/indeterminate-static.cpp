/* cf-test
purpose = "Reject a variable with static storage duration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() { static int n [[indeterminate]]; } // cf-fail
