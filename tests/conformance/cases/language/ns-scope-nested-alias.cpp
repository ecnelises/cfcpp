/* cf-test
purpose = "A nested qualifier may be followed by an alias for another namespace."
clauses = ["namespace.udir", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace Main {
namespace Values {
inline constexpr int value = 42;
}
namespace Part {
namespace Child = Values;
}
} // namespace Main
namespace Other {
using namespace Main;
constexpr int from_child() { return Part::Child::value; }
} // namespace Other
int main() { return Other::from_child(); }
