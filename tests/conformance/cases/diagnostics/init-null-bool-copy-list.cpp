/* cf-test
purpose = "Copy-list-initialization of bool does not make the nullptr_t argument explicit."
clauses = ["dcl.init", "conv.bool", "dcl.init.list"]
mode = "diagnose"
code = "E.type.conversion"
*/
bool b = {nullptr}; // cf-fail
