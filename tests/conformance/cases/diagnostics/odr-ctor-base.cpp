/* cf-test
purpose = "The implicit default constructor must call the same direct base constructor in both units."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-ctor-base.cc"]
*/
struct A {};
constexpr int tag(...) { return 2; }
template<class T> struct B {
  B() requires (tag(T{}) == 1) {}
  B(int = 0) requires (tag(T{}) == 2) {}
};
struct D : B<A> {};
D value2; // cf-fail
