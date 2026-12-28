/* cf-test
purpose = "Diagnose a second definition even if the first uses an alias and a default argument."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T, int V = 40> constexpr int value = 2;
using Number = int;
template<> constexpr int value<Number> = 40;
template<> constexpr int value<int, 40> = 2; // cf-fail
