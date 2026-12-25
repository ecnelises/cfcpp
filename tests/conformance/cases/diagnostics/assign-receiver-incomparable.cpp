/* cf-test
purpose = "Neither const nor volatile reference binding dominates the other for a mutable source."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct Cell {
  void operator=(const Cell&);
  void operator=(volatile Cell&);
};
struct Row { mutable Cell c; };
void copy(Row& a, const Row& b) {
  a = b; // cf-fail
}
