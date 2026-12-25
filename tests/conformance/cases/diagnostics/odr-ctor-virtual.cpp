/* cf-test
purpose = "A most-derived default constructor initializes the shared virtual base."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-ctor-virtual.cc"]
*/
struct A {};
constexpr int tag(...) { return 2; }
template<class T> struct B {
  B() requires (tag(T{}) == 1) {}
  B(int = 0) requires (tag(T{}) == 2) {}
};
struct D : virtual B<A> {};
D value2; // cf-fail
