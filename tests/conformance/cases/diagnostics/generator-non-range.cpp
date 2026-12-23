/* cf-test
purpose = "Constrain elements_of to range types."
clauses = ["range.elementsof"]
mode = "diagnose"
code = "E.template"
years = [23,26]
*/
#include <generator>
std::ranges::elements_of<int> x; // cf-fail
