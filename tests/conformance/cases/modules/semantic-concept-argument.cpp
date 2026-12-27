/* cf-test
purpose = "Carry concept arguments through a module, a shadowing parameter and two directions of constrained overload resolution."
clauses = ["module.interface", "temp.arg.template", "temp.constr.normal", "temp.constr.order", "temp.constr.concept"]
mode = "run"
years = [26]
result = 42
units = ["units/semantic_concept_argument.cppm"]
*/
import semantic_concept_argument;
template<class T> concept Local = sizeof(T) == 8;
static_assert(Apply<int, Sized> && !Apply<double, Small>);
static_assert(!Forward<Local, int> && Forward<Local, double>);
static_assert(Nested<int, Apply, Small> && !Nested<double, Apply, Small>);
static_assert(Nested<double, Apply, Local> && !Nested<int, Apply, Local>);
static_assert(rank(0) == 21 && rank(0.0) == 1);
static_assert(pick(0) == 21 && pick(0.0) == 2);
int main() { return rank(0) + pick(0); }
