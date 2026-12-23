/* cf-test
purpose = "A braced list cannot supply a placeholder return type."
clauses = ["dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.return"
*/
#include <initializer_list>
auto f() { return {1, 2}; } // cf-fail
