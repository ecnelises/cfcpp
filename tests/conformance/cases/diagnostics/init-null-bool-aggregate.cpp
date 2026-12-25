/* cf-test
purpose = "A scalar aggregate element is copy-initialized from its clause."
clauses = ["dcl.init", "conv.bool", "dcl.init.aggr"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct X { bool b; };
X x{nullptr}; // cf-fail
