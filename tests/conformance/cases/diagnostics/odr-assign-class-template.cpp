/* cf-test
purpose = "Compare the selected member assignments of corresponding class template specializations."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "diagnose"
code = "E.odr.ifndr.assignment"
units = ["units/odr-assign-class-template.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  int n = 0;
  void operator=(const Cell&) requires (tag(T{}) == 1) { n = 1; }
  void operator=(const volatile Cell&) requires (tag(T{}) == 2) { n = 2; }
};
template<class T> struct Row { Cell<T> c; };
using Box = Row<Tag>;
void two(Box& a, Box& b) { a = b; } // cf-fail
