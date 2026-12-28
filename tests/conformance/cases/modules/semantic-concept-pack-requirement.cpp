/* cf-test
purpose = "Separate packs expanded in an argument list from a fold over concept arguments, including a compound requirement and a default from the declared concept head."
clauses = ["module.interface", "temp.arg.template", "temp.param", "temp.variadic", "expr.prim.req", "temp.constr.fold"]
mode = "run"
years = [26]
result = 42
units = ["units/semantic_concept_pack_requirement.cppm"]
*/
import semantic_concept_pack_requirement;

template<class T> concept Four = sizeof(T) == 4;
template<class T> concept Sized = sizeof(T) > 0;
template<class T, int N> concept Exact = sizeof(T) == N;
template<class T, int N = 8> concept Fits = sizeof(T) <= N;
static_assert(Each<char> && Each<int, Four, Sized> && !Each<char, Sized, Four>);
static_assert(Checks<char, Four, Sized> && !Checks<double, Four>);
static_assert(Defaults<int, Exact, Fits> && !Defaults<double, Fits>);
int main() { return 42; }
