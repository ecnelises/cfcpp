/* cf-test
purpose = "A static pointer downcast from a virtual base is ill-formed."
clauses = ["expr.static.cast","class.mi"]
mode = "diagnose"
code = "E.cast.virtual-base"
*/
struct V {};
struct A : virtual V {};
A *down(V *v) { return static_cast<A *>(v); } // cf-fail
