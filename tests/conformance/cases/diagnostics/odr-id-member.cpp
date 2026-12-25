/* cf-test
purpose = "Check defaults on member declarators inside corresponding class definitions."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-member.cc"]
*/
template<class T = int> struct Box;
struct Holder {
    Box<>* ptr; // cf-fail
};
