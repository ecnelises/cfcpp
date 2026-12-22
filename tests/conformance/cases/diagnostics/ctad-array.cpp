/* cf-test
purpose = "The array deduction guide requires all deduced element types to agree."
clauses = ["array.cons"]
mode = "diagnose"
code = "E.template.deduction"
*/
#include <array>
std::array bad{10, 12L}; // cf-fail
