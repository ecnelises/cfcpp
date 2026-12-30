/* cf-test
purpose = "Reject a temporary copy source that requires an explicit constructor with two arguments."
clauses = ["over.match.list", "over.match.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Pair {
  explicit Pair(int, int);
};
Pair item({6, 7}); // cf-fail
