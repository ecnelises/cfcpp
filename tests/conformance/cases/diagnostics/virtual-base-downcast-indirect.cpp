/* cf-test
purpose = "Reject static downcasts from a base of a virtual base."
clauses = ["expr.static.cast","class.mi"]
mode = "diagnose"
code = "E.cast.virtual-base"
*/
struct V {};
struct Parent : V {};
struct A : virtual Parent {};
A *down(V *v) { return static_cast<A *>(v); } // cf-fail
