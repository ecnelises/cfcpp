/* cf-test
purpose = "A single braced argument cannot use an explicit constructor to initialize the copy parameter."
clauses = ["dcl.init.list", "over.match.ctor", "over.ics.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct Pair { explicit Pair(int, int); };
Pair invalid({1, 2}); // cf-fail
