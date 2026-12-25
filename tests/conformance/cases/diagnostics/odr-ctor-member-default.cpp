/* cf-test
purpose = "A member initializer resolving different constructor overloads in corresponding class definitions violates the ODR."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-ctor-member-default.cc"]
*/
struct X { X(int, int); X(int, int, int); };
X::X(int, int = 0, int = 0) {}
class D { X x = 0; }; // cf-fail
D d2;
