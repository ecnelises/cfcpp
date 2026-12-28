/* cf-test
purpose = "Reject an explicit variable specialization after instantiation."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<auto I> constexpr int value = 0;
static_assert(value<42> == 0);
template<> constexpr int value<42> = 42; // cf-fail
