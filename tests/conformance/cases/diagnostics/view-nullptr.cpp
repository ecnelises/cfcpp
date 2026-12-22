/* cf-test
purpose = "The null pointer literal selects the deleted string view constructor since C++23."
clauses = ["string.view.cons"]
mode = "diagnose"
years = [23,26]
code = "E.overload.deleted"
*/
#include <string_view>
std::string_view bad=nullptr; // cf-fail
