/* cf-test
purpose = "Populating the class specialization cache with explicit arguments must preserve evidence for a later omitted argument."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-cached.cc"]
*/
template<int I = 21> struct Box;
inline int check() {
    auto n = sizeof(Box<21>*);
    return n + sizeof(Box<>*); // cf-fail
}
