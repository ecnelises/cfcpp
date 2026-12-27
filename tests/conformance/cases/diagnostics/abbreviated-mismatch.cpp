/* cf-test
purpose = "A qualified abbreviated member definition must correspond to an existing declaration."
clauses = ["dcl.fct", "temp.mem", "temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
struct Value { int read(auto); };
int Value::read(auto *p) { return *p; } // cf-fail
