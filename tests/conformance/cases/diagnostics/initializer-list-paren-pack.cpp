/* cf-test
purpose = "Several expressions in parentheses cannot supply an initializer_list backing array."
clauses = ["dcl.init", "dcl.init.list", "over.match.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <initializer_list>
std::initializer_list<int> invalid(20, 22); // cf-fail
