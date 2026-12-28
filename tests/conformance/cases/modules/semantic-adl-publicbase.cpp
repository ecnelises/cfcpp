/* cf-test
purpose = "Include the namespace of a public base in the ADL set for a template call."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_publicbase.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_publicbase;
namespace N {
struct A {};
int pick(A) { return 42; }
} // namespace N
namespace Q {
struct B : N::A {};
} // namespace Q
int main() { return run(Q::B{}); }
