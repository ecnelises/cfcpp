/* cf-test
purpose = "Retain the class template default in the type specifiers shared by inline objects."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-object.cc"]
*/
template<class T = signed> struct Box;
inline Box<> *first = nullptr, *second = nullptr; // cf-fail
