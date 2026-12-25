/* cf-test
purpose = "A satisfied concept-id still consumes a default argument in the definition that uses it."
clauses = ["basic.def.odr", "temp.param", "temp.concept"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-id-concept.cc"]
*/
using Element = long;
template<class T = Element> concept Good = true;
inline int check() { return Good<> ? 21 : 0; } // cf-fail
