/* cf-test
purpose = "A deleted const copy is considered when determining the form of an implicit copy parameter."
clauses = ["class.copy.ctor", "meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct Value { Value(Value&) = default; Value(const Value&) = delete; };
struct Row { Value v; };
static_assert(!std::is_constructible_v<Row, Row&>);
