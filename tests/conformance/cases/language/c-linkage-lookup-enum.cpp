/* cf-test
purpose = "Discover a matching C declaration through an enumeration."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace a {
enum Value { v = 42 };
extern "C" int probe(Value);
} // namespace a
extern "C" int probe(a::Value v) { return v; }
int main() { return probe(a::v); }
