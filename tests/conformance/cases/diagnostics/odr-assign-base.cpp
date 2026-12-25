/* cf-test
purpose = "Compare the assignment functions selected for direct bases by an implicit copy assignment."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "diagnose"
code = "E.odr.ifndr.assignment"
units = ["units/odr-assign-base.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  int n = 0;
  void operator=(const Cell&) requires (tag(T{}) == 1) { n = 1; }
  void operator=(const volatile Cell&) requires (tag(T{}) == 2) { n = 2; }
};
struct Box : Cell<Tag> {};
void two(Box& a, Box& b) { a = b; } // cf-fail
