/* cf-test
purpose = "The shared C function wins by exact match."
clauses = ["over.match.best"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int probe(int);
}
namespace b {
extern "C" int probe(int n) { return n; }
} // namespace b
using a::probe;
using b::probe;
int probe(long) { return 0; }
int main() { return probe(42); }
