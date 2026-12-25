/* cf-test
purpose = "Move assignment of an array of class objects must select the same function in both units."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "diagnose"
code = "E.odr.ifndr.assignment"
units = ["units/odr-assign-move-array.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  int n = 0;
  void operator=(Cell&&) requires (tag(T{}) == 1) { n = 1; }
  void operator=(const Cell&&) requires (tag(T{}) == 2) { n = 2; }
};
struct Box { Cell<Tag> c[2]; };
void two(Box& a, Box& b) { a = static_cast<Box&&>(b); } // cf-fail
