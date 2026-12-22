/* cf-test
purpose = "A member constructor template deduces independently of the enclosing class parameters."
clauses = ["temp.mem","temp.deduct.call","over.match.ctor"]
mode = "constexpr"
*/
template<class T> struct Box {
  T value;
  template<class U> constexpr explicit Box(U x):value{x} {}
};
constexpr Box<long> box(42);
static_assert(box.value==42);
