/* cf-test
purpose = "An enumerator initializer can use a class template default that does not change its value."
clauses = ["basic.def.odr", "temp.param", "dcl.enum"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-enum.cc"]
*/
template<class T = int> struct Box;
enum class Width {
    size = sizeof(Box<>*) // cf-fail
};
