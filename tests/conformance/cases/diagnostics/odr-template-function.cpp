/* cf-test
purpose = "Different bodies of a corresponding function template violate the ODR before any specialization is needed."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-template-function.cc"]
*/
template<class T> int value(T) { return 22; } // cf-fail
