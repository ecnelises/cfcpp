/* cf-test
purpose = "Check the number of arguments in an unused variable specialization."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> constexpr int value = 0;
template<> constexpr int value<int, double> = 42; // cf-fail
