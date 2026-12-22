/* cf-test
purpose = "A trailing constant template parameter pack accepts a sequence of values."
clauses = ["temp.param","temp.variadic"]
mode = "constexpr"
*/
template<int... I> constexpr int sum() { return (0 + ... + I); }
static_assert(sum<1, 2, 3>() == 6 && sum<>() == 0);
