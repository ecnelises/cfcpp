/* cf-test
purpose = "Find the namespace of a class template argument through a global specialization."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_assoc.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_assoc;
template<class T> struct Box {};
namespace N {
struct X {};
int pick(Box<X>) { return 42; }
} // namespace N
int main() { return run(Box<N::X>{}); }
