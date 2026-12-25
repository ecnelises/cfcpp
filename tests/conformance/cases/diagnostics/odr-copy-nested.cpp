/* cf-test
purpose = "Compare constructor selection in the implicit copy of an indirectly copied member across translation units."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-copy-nested.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  Cell() = default;
  Cell(const Cell&) requires (tag(T{}) == 1) {}
  Cell(const volatile Cell&) requires (tag(T{}) == 2) {}
};
struct Inner { Cell<Tag> leaf; };
struct Box { Inner value; };
void two(Box& arg) { Box local = arg; } // cf-fail
