/* cf-test
purpose = "Keep the declared class identity through a provider alias and dependent defaults."
clauses = ["module.interface", "module.import", "temp.constr.normal", "temp.constr.atomic"]
units = ["units/semantic_concept_identity.cppm"]
mode = "run"
result = 42
*/
import semantic_concept_identity;
template<class T> struct Box { double other; };
int main() { return evaluate(0); }
