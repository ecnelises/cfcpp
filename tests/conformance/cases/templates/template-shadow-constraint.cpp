/* cf-test
purpose = "A trailing boolean constraint is not a local parameter list."
clauses = ["temp.local", "temp.constr.decl"]
mode = "constexpr"
*/
template<bool Left, bool Right> struct Box {
  static constexpr int value() requires (Left && Right) { return 42; }
};
static_assert(Box<true, true>::value() == 42);
