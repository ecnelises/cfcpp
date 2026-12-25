/* cf-test
purpose = "A partial specialization is compared against the same pattern."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-template-partial.cc"]
*/
template<class T> struct Box;
template<class T> struct Box<T *> { long value; }; // cf-fail
