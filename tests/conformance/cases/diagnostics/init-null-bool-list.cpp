/* cf-test
purpose = "An initializer_list backing array copy-initializes each bool."
clauses = ["dcl.init", "conv.bool", "dcl.init.list"]
mode = "diagnose"
code = "E.type.conversion"
*/
#include <initializer_list>
std::initializer_list<bool> a{nullptr}; // cf-fail
