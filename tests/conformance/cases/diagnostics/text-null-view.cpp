/* cf-test
purpose = "Reject construction of a view from nullptr."
clauses = ["string.view.cons"]
mode = "diagnose"
code = "E.overload.deleted"
years = [23,26]
*/
#include <string>
std::string_view v(nullptr); // cf-fail
