/* cf-test
purpose = "Complete a template declared inside a namespace in a linkage specification."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_namespace.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_namespace;
int call() { return words::f(42); }
namespace words {
template<class U> int f(U n) { return n; }
} // namespace words
int main() { return call(); }
