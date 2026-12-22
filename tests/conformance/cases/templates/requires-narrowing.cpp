/* cf-test
purpose = "A narrowing conversion in a dependent simple requirement makes it false"
clauses = ["expr.prim.req","dcl.init.list"]
mode = "constexpr"
*/
template <class T> struct Slot {
  T a[1];
};
template <class T, class U>
concept Fits = requires(U u) { Slot<T>{{u}}; };
static_assert(Fits<long, int> && !Fits<short, int>);
static_assert(!Fits<float, int> && !Fits<bool, int *>);
