/* cf-test
purpose = "Compare constructor selection in the implicit copy of the second member even when the first matches across translation units."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "diagnose"
code = "E.odr.ifndr.constructor"
units = ["units/odr-copy-second.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  Cell() = default;
  Cell(const Cell&) requires (tag(T{}) == 1) {}
  Cell(const volatile Cell&) requires (tag(T{}) == 2) {}
};
struct First { First() = default; First(const First&) {} };
struct Box { First fixed; Cell<Tag> differing; };
void two(Box& arg) { Box local = arg; } // cf-fail
