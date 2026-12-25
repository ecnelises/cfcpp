/* cf-test
purpose = "Value initialization of a non-aggregate still invokes the implicit default constructor."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-ctor-value.cc"]
*/
struct A {};
constexpr int tag(...) { return 2; }
template<class T> struct B {
  B() requires (tag(T{}) == 1) {}
  B(int = 0) requires (tag(T{}) == 2) {}
};
class D { B<A> b; };
D value2{}; // cf-fail
