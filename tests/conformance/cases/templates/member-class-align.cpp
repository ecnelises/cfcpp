/* cf-test
purpose = "Completing an instantiated nested class respects an explicit alignment and the natural alignment of an unannotated member class."
clauses = ["temp.inst", "dcl.align"]
mode = "constexpr"
*/
template<class T> struct Holder {
  struct A { T value; };
  struct alignas(16) B { T value; };
};
static_assert(alignof(Holder<int>::A) == alignof(int));
static_assert(alignof(Holder<int>::B) == 16);
