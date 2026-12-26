/* cf-test
purpose = "An unnamed constant parameter and unnamed function parameters do not bind the type name."
clauses = ["temp.local"]
mode = "constexpr"
*/
template<class T, const T> struct Tag {
  static constexpr T value = 42;
};
template<class T> constexpr int take(const T, const T &, T (*)(T)) {
  return Tag<T, 7>::value;
}
static_assert(take<int>(1, 2, nullptr) == 42);
