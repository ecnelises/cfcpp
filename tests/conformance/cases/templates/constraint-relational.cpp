/* cf-test
purpose = "A relational operand before a template-id retains constraint short circuiting"
clauses = ["temp.constr.op"]
mode = "constexpr"
*/
template <int I> struct Check {
  static_assert(I < 3);
  static constexpr bool valid = true;
};
template <int I>
concept Small = I < 3 && Check<I>::valid;
template <int I>
concept Good = I < 3 || Check<I - 3>::valid;
static_assert(Small<2>);
static_assert(!Small<3>);
static_assert(Good<4>);
