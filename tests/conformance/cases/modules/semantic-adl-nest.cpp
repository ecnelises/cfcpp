/* cf-test
purpose = "Use the result type of a dependent call to find a second function by ADL."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_nest.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_nest;
namespace N {
struct X {};
struct Y {};
Y pick(X) { return {}; }
int read(Y) { return 42; }
} // namespace N
int main() { return run(N::X{}); }
