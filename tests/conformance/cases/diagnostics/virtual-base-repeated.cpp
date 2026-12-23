/* cf-test
purpose = "A direct base-specifier may contain virtual only once."
clauses = ["class.derived"]
mode = "diagnose"
code = "E.class.base"
*/
struct V {};
struct D : virtual virtual V {}; // cf-fail
