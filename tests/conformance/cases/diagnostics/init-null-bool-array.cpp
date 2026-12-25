/* cf-test
purpose = "The outer braces of an array do not directly initialize each bool element."
clauses = ["dcl.init", "conv.bool", "dcl.init.aggr"]
mode = "diagnose"
code = "E.type.conversion"
*/
bool a[]{nullptr}; // cf-fail
