/* cf-test
purpose = "An unrelated earlier template-id in the same function does not hide a conflicting later default."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-late-site.cc"]
*/
template<class T = int> struct First;
template<class T = signed> struct Second;
inline int check() {
    return sizeof(First<>*) + sizeof(Second<>*); // cf-fail
}
