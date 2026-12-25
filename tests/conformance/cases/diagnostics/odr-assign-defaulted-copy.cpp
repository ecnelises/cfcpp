/* cf-test
purpose = "Corresponding defaulted copy constructors must select the same constructor for a subobject."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-assign-defaulted-copy.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  int n = 0;
  Cell(const Cell&) requires (tag(T{}) == 1) {}
  Cell(const volatile Cell&) requires (tag(T{}) == 2) {}
};
struct Box { Cell<Tag> c; Box(const Box&) = default; };
void two(Box& a, Box& b) { Box x(b); } // cf-fail
