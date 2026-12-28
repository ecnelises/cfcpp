/* cf-test
purpose = "Exclude non-template functions during ADL after an empty explicit list."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_empty;
namespace N {
template<class T> struct X {};
int pick(X<int>) { return 1; }
template<class U> int pick(X<U>) { return 42; }
} // namespace N
int main() { return run(N::X<int>{}); }
