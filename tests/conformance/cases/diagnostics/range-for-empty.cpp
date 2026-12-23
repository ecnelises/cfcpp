/* cf-test
purpose = "An empty list does not supply an element type for auto."
clauses = ["dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.list"
*/
#include <initializer_list>
auto empty = {}; // cf-fail
