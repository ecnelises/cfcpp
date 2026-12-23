/* cf-test
purpose = "Reject a reference downcast from a shared virtual parent."
clauses = ["expr.static.cast","class.mi"]
mode = "diagnose"
code = "E.cast.virtual-base"
*/
struct V {};
struct A : virtual V {};
A &down(V &v) { return static_cast<A &>(v); } // cf-fail
