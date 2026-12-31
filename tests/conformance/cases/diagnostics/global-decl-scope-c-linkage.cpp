/* cf-test
purpose = "Keep qualification checks in a language linkage specification."
clauses = ["dcl.meaning", "dcl.link"]
mode = "diagnose"
code = "E.namespace.definition"
*/
extern "C" int ::g() { return 42; } // cf-fail
int main() { return g(); }
