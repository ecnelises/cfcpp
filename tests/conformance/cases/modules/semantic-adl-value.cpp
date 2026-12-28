/* cf-test
purpose = "Forward an explicit integral argument to a template found only by ADL."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_value.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_value;
namespace N {
struct X {};
template<int I> int pick(X) { return I + 2; }
} // namespace N
int main() { return run<40>(N::X{}); }
