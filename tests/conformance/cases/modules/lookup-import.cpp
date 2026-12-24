/* cf-test
purpose = "An imported template keeps its ordinary overload set and finds associated functions in the importer"
clauses = ["temp.dep.candidate", "module.import", "basic.lookup.argdep"]
mode = "run"
result = 42
units = ["units/lookup.cppm"]
*/
import lookup;
int pick(int) { return 0; }
namespace N {
struct X {};
int pick(X) { return 22; }
}
int main() { return run(1) + run(N::X{}); }
