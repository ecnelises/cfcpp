/* cf-test
purpose = "A member assignment's value parameter needs access to its copy constructor when the containing assignment is defined."
clauses = ["class.copy.assign", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Cell {
  Cell() = default;
  Cell& operator=(Cell) { return *this; }
private:
  Cell(const Cell&) {}
};
struct Row { Cell c; };
void assign(Row& x, const Row& y) {
  x = y; // cf-fail
}
