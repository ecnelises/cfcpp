/* cf-test
purpose = "A default template argument at a function call can itself rely on a default template argument."
clauses = ["basic.def.odr", "temp.param", "temp.arg.explicit"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-function.cc"]
*/
template<class T = signed int> struct Inner;
template<class T = Inner<>> int read(); // cf-fail
inline int check() { return read<>(); }
