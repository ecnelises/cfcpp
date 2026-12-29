/* cf-test
purpose = "Prefer a deduced exact match to the shared function requiring conversion."
clauses = ["over.match.best"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value(long, int = 7);
}
namespace b {
extern "C" int inspect_value(long x, int y = 12) { return x + y; }
} // namespace b
using a::inspect_value;
using b::inspect_value;
template<class T> int inspect_value(T n) { return n; }
int main() { return inspect_value(42); }
