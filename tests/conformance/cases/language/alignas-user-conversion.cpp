/* cf-test
purpose = "A literal class can provide a unique implicit integral conversion for an alignment operand."
clauses = ["dcl.align", "expr.const", "class.conv.fct"]
mode = "constexpr"
*/
struct Alignment {
    constexpr operator int() const { return 8; }
    constexpr operator double() const { return 3.0; }
};
constexpr Alignment value{};
struct alignas(value) Item { char c; };
static_assert(alignof(Item) == 8);
