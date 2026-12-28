/* cf-test
purpose = "Require a primary template for an explicit variable specialization."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<> constexpr int absent<42> = 40; // cf-fail
