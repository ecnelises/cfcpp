/* cf-test
purpose = "A same-spelled alignment operand keeps its qualifier when the template name is replaced with a specialization."
clauses = ["dcl.align", "temp.inst"]
mode = "constexpr"
*/
namespace Size { constexpr int Block = 8; }
template<class T> struct alignas(Size::Block) Block { T value; };
static_assert(alignof(Block<char>) == 8);
