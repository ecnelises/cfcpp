/* cf-test
purpose = "Observe assignment of a class subobject even inside a member array."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "diagnose"
code = "E.odr.ifndr.assignment"
units = ["units/odr-assign-nested.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  int n = 0;
  void operator=(const Cell&) requires (tag(T{}) == 1) { n = 1; }
  void operator=(const volatile Cell&) requires (tag(T{}) == 2) { n = 2; }
};
struct Entry { Cell<Tag> c; };
struct Box { Entry values[2]; };
void two(Box& a, Box& b) { a = b; } // cf-fail
