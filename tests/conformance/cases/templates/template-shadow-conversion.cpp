/* cf-test
purpose = "The target type of a conversion operator does not declare a member of that name."
clauses = ["temp.local"]
mode = "constexpr"
*/
template<class T> struct Box {
  T value;
  constexpr operator T() const { return value; }
};
static_assert(int(Box<int>{42}) == 42);
