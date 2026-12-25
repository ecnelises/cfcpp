/* cf-test
purpose = "The implicit definitions of an explicitly defaulted assignment must refer to the same operators."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "diagnose"
code = "E.odr.ifndr.assignment"
units = ["units/odr-assign-defaulted.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  int n = 0;
  void operator=(const Cell&) requires (tag(T{}) == 1) { n = 1; }
  void operator=(const volatile Cell&) requires (tag(T{}) == 2) { n = 2; }
};
struct Box { Cell<Tag> c; Box& operator=(const Box&) = default; };
void two(Box& a, Box& b) { a = b; } // cf-fail
