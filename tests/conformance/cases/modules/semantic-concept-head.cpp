/* cf-test
purpose = "Apply the declared inner default and its enclosing value before binding the supplied concept, including a consumer-local concept."
clauses = ["module.interface", "temp.arg.template", "temp.param", "temp.constr.concept", "temp.arg.nontype"]
mode = "run"
years = [26]
result = 42
units = ["units/semantic_concept_head.cppm"]
*/
import semantic_concept_head;
template<class T, int N> concept Local = sizeof(T) == N;
static_assert(Width<double> && !Width<int>);
static_assert(DefaultWidth<int, Width> && !DefaultWidth<double, Width>);
static_assert(GivenWidth<8, Local, double> && !GivenWidth<8, Local, int>);
int main() { return checked<Width>(20) + checked<Local>(22); }
