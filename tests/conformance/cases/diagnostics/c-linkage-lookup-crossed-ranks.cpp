/* cf-test
purpose = "Retain ordinary ambiguity when each viable function has a better argument."
clauses = ["over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
extern "C" int inspect_value(long, int = 7);
}
namespace b {
extern "C" int inspect_value(long x, int y = 12) { return x + y; }
} // namespace b
using a::inspect_value;
using b::inspect_value;
template<class T> int inspect_value(T v, double) { return 0; }
int main() { return inspect_value(42, 0); } // cf-fail
