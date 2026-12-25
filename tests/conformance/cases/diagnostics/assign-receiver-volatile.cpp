/* cf-test
purpose = "A volatile class member cannot bind to an unqualified implicit object parameter."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct Cell {
  void operator=(const volatile Cell&);
};
struct Row { volatile Cell c; };
void copy(Row& a, const Row& b) {
  a = b; // cf-fail
}
