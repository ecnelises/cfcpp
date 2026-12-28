/* cf-test
purpose = "Diagnose two explicit variable specializations with the same converted value."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<unsigned I> constexpr int value = 0;
template<> constexpr int value<42> = 42;
template<> constexpr int value<42u> = 42; // cf-fail
