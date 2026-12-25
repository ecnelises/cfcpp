/* cf-test
purpose = "Form every written alias argument, including cv-qualified pointers and collapsed references"
clauses = ["temp.alias", "temp.deduct.type", "dcl.ref", "dcl.ptr"]
mode = "constexpr"
*/
template<class...> using Discard = void;
template<class T, class = void> struct Test {
  static constexpr bool valid = false;
};
template<class T> struct Test<T, Discard<T const* volatile, T&&>> {
  static constexpr bool valid = true;
};
struct Incomplete;
using Qualified = int() const;
static_assert(Test<Incomplete>::valid);
static_assert(Test<volatile int>::valid);
static_assert(Test<int[2]>::valid);
static_assert(Test<int()>::valid);
static_assert(!Test<int&>::valid);
static_assert(!Test<const void>::valid);
static_assert(!Test<Qualified>::valid);
