/* cf-test
purpose = "Preserve named and dependent concept defaults when importing and ordering constrained functions."
clauses = ["module.interface", "temp.arg.template", "temp.param", "temp.constr.normal", "temp.constr.order", "temp.constr.concept"]
mode = "run"
years = [26]
result = 42
units = ["units/semantic_concept_default.cppm"]
*/
import semantic_concept_default;

template<class T> concept Byte = sizeof(T) == 1;
static_assert(!Width<char> && Width<int>);
static_assert(Width<char, Byte> && !Width<int, Byte>);
static_assert(Width<double, Byte, Eight>);
static_assert(rank(0) == 2 && rank(0.0) == 40);
int main() { return rank(0) + rank(0.0); }
