/* cf-test
purpose = "A member operator taking its source by value must not bypass a deleted copy constructor."
clauses = ["class.copy.assign", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct Cell {
  Cell(const Cell&) = delete;
  Cell& operator=(Cell);
};
struct Row { Cell c; };
void assign(Row& x, const Row& y) {
  x = y; // cf-fail
}
