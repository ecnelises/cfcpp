/* cf-test
purpose = "A class cannot specify the same virtual base twice directly."
clauses = ["class.mi"]
mode = "diagnose"
code = "E.class.base"
*/
struct V {};
struct D : virtual V, virtual V {}; // cf-fail
