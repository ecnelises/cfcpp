/* cf-test
purpose = "An array of unknown bound cannot supply a value for a deduced bound"
clauses = ["temp.deduct.type", "dcl.array"]
mode = "constexpr"
*/
template <class> struct Bound {
  static constexpr int value = -1;
};
template <class T, decltype(sizeof(0)) N> struct Bound<T[N]> {
  static constexpr int value = N;
};
static_assert(Bound<int[]>::value == -1);
static_assert(Bound<const int[][2]>::value == -1);
static_assert(Bound<volatile int[3][2]>::value == 3);
