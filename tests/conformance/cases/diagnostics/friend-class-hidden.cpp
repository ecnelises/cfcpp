/* cf-test
purpose = "An unqualified friend-only class is hidden from ordinary lookup."
clauses = ["class.friend", "basic.scope"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct X { friend struct Hidden; };
Hidden *p; // cf-fail
