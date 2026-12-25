/* cf-test
purpose = "A qualified class definition can repeat a namespace-scope forward declaration's alignment."
clauses = ["dcl.align", "class.pre"]
mode = "constexpr"
*/
namespace N { struct alignas(8) X; }
struct alignas(8) N::X { char value; };
static_assert(alignof(N::X) == 8);
