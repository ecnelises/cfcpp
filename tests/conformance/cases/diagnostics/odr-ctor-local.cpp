/* cf-test
purpose = "Default initialization in unrelated function bodies still requires the same member constructor."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-ctor-local.cc"]
*/
struct A {};
constexpr int tag(...) { return 2; }
template<class T> struct B {
  B() requires (tag(T{}) == 1) {}
  B(int = 0) requires (tag(T{}) == 2) {}
};
struct D : B<A> {};
void use2() { D d; } // cf-fail
