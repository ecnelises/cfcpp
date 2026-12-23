/* cf-test
purpose = "Only one access specifier can appear in each direct base-specifier."
clauses = ["class.derived"]
mode = "diagnose"
code = "E.class.base"
*/
struct V {};
struct X : public protected virtual V {}; // cf-fail
