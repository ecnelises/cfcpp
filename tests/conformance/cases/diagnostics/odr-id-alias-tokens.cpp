/* cf-test
purpose = "Default template arguments used in an alias-id contribute their tokens even when the resulting types are identical."
clauses = ["basic.def.odr", "temp.param", "temp.alias"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-alias-tokens.cc"]
*/
template<class T = int> using Erase = int;
inline int check() { return sizeof(Erase<>); } // cf-fail
