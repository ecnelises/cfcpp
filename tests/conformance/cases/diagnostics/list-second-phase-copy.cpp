/* cf-test
purpose = "Exclude a user-defined conversion from a nested list to a copy parameter during phase two of list-initialization."
clauses = ["over.best.ics", "over.match.list", "over.ics.list"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Pair {
  Pair(int, int);
  Pair(const Pair &);
};
Pair invalid{{1, 2}}; // cf-fail
