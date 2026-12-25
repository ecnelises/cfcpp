/* cf-test
purpose = "Observe the constructor called by a default member initializer of an instantiated class template."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-ctor-template-default.cc"]
*/
struct X { X(int, int); X(int, int, int); };
X::X(int, int = 0, int = 0) {}
template<class T> class D { X x = 0; };
D<int> d2; // cf-fail
