/* cf-test
purpose = "Compare constructor selection in the implicit move of a non-virtual base across translation units."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-move-base.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  Cell() = default;
  Cell(Cell&&) requires (tag(T{}) == 1) {}
  Cell(const Cell&) {}
};
struct Box : Cell<Tag> {};
void two(Box& arg) { Box local = static_cast<Box&&>(arg); } // cf-fail
