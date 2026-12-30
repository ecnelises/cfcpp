/* cf-test
purpose = "Pass the underlying unsigned value to a constant expression function after an opaque declaration."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
namespace A {
enum E : unsigned;
constexpr int add(unsigned x) { return x + 2; }
enum E : unsigned { X = 40, Y = add(::A::X) };
} // namespace A
int main() { return A::Y; }
