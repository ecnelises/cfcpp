/* cf-test
purpose = "Compare the layouts of corresponding completed class template specializations."
clauses = ["basic.def.odr", "cpp.pragma"]
mode = "diagnose"
code = "E.odr.layout"
units = ["units/odr-layout-template.cc"]
*/
template<class T> struct Box { char c; T t; };
static_assert(sizeof(Box<int>) == 8); // cf-fail
