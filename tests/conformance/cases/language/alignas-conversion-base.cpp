/* cf-test
purpose = "An inherited integral conversion can supply an alignment and a switch operand."
clauses = ["dcl.align", "stmt.switch", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Base { constexpr operator int() const { return 8; } };
struct Derived : Base {};
constexpr Derived d{};
struct alignas(d) Data { char c; };
static_assert(alignof(Data) == 8);
int main() {
    switch (d) {
    case 8: return 42;
    default: return 1;
    }
}
