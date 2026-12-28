/* cf-test
purpose = "Deduce a function template found only by ADL in the importing unit."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_templated.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_templated;
namespace N {
struct X {};
template<class T> int pick(T) { return 42; }
} // namespace N
int main() { return run(N::X{}); }
