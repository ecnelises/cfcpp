/* cf-test
purpose = "Compare constructor selection in the implicit move of an indirectly copied member across translation units."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-move-nested.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  Cell() = default;
  Cell(Cell&&) requires (tag(T{}) == 1) {}
  Cell(const Cell&) {}
};
struct Inner { Cell<Tag> leaf; };
struct Box { Inner value; };
void two(Box& arg) { Box local = static_cast<Box&&>(arg); } // cf-fail
