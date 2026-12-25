/* cf-test
purpose = "Corresponding nested template-ids must name the same declaration even if both aliases discard the default."
clauses = ["basic.def.odr", "temp.param", "temp.alias"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-nested-callee.cc"]
*/
namespace A { template<class T = int> using Select = int; }
namespace B { template<class T = int> using Select = int; }
using A::Select;
template<class T = Select<>> struct Outer; // cf-fail
inline int check() { return sizeof(Outer<>*); }
