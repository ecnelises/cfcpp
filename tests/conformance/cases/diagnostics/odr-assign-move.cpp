/* cf-test
purpose = "Compare the operators selected by implicit move assignments independently of copy assignment."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "diagnose"
code = "E.odr.ifndr.assignment"
units = ["units/odr-assign-move.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  int n = 0;
  void operator=(Cell&&) requires (tag(T{}) == 1) { n = 1; }
  void operator=(const Cell&&) requires (tag(T{}) == 2) { n = 2; }
};
struct Box { Cell<Tag> c; };
void two(Box& a, Box& b) { a = static_cast<Box&&>(b); } // cf-fail
