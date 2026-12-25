/* cf-test
purpose = "Compare constructor selection in the implicit move of a result object across translation units."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-move-result.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  Cell() = default;
  Cell(Cell&&) requires (tag(T{}) == 1) {}
  Cell(const Cell&) {}
};
struct Box { Cell<Tag> data; };
Box use2(Box& arg) { return static_cast<Box&&>(arg); } // cf-fail
