/* cf-test
purpose = "Compare constructor selection in the implicit move of an array element across translation units."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-move-array.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  Cell() = default;
  Cell(Cell&&) requires (tag(T{}) == 1) {}
  Cell(const Cell&) {}
};
struct Box { Cell<Tag> part[2][3]; };
void two(Box& arg) { Box local = static_cast<Box&&>(arg); } // cf-fail
