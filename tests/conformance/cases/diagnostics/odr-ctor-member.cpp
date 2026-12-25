/* cf-test
purpose = "Check the selected constructor of an ordinary non-static data member."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-ctor-member.cc"]
*/
struct A {};
constexpr int tag(...) { return 2; }
template<class T> struct B {
  B() requires (tag(T{}) == 1) {}
  B(int = 0) requires (tag(T{}) == 2) {}
};
struct D { B<A> b; };
D value2; // cf-fail
