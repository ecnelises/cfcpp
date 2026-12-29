/* cf-test
purpose = "Prefer the better C++ conversion sequence."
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
int probe(long) { return 42; }
int main() { return probe(0L); }
