/* cf-test
purpose = "An empty template argument list excludes a non-template found only at instantiation."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_empty;
namespace N {
struct X {};
template<class T> int pick(T) { return 42; }
int pick(X) { return 0; }
} // namespace N
int main() { return run(N::X{}); }
