/* cf-test
purpose = "An unused primary class template is still subject to definition consistency."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-template-class.cc"]
*/
template<class T> struct Cell { T *value; }; // cf-fail
