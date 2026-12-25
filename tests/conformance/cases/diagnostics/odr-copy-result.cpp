/* cf-test
purpose = "Compare constructor selection in the implicit copy of a result object across translation units."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-copy-result.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  Cell() = default;
  Cell(const Cell&) requires (tag(T{}) == 1) {}
  Cell(const volatile Cell&) requires (tag(T{}) == 2) {}
};
struct Box { Cell<Tag> data; };
Box use2(Box& arg) { return arg; } // cf-fail
