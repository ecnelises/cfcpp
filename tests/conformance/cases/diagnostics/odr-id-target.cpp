/* cf-test
purpose = "Calls retained inside a default used in a type-id refer to corresponding functions across translation units."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-id-target.cc"]
*/
namespace Right { constexpr int read() { return 42; } }
using Right::read;
template<int V = read()> struct Box; // cf-fail
inline int check() { return sizeof(Box<>*); }
