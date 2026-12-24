/* cf-test
purpose = "Namespace using declarations and directives expose functions only from their own declaration point"
clauses = ["temp.dep.candidate", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace A {
int pick(int) { return 0; }
}
namespace B {
template <class T> int choose(T) { return 0; }
}
int pick(long) { return 20; }
int choose(long) { return 22; }
template <class T> int before(T x) { return pick(x) + choose(x); }
using namespace A;
using B::choose;
template <class T> int after(T x) { return pick(x) + choose(x); }
int main() { return before(1) + after(1); }
