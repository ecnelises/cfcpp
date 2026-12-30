/* cf-test
purpose = "Reject an explicit instantiation without a reachable template."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template int v<int>; // cf-fail
int main() { return 42; }
