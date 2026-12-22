/* cf-test
purpose = "An invalid call requiring a deleted copy constructor is a failed dependent requirement"
clauses = ["expr.prim.req","class.copy.ctor"]
mode = "constexpr"
*/
struct X {
  X(const X &) = delete;
};
void use(X);
template <class T>
concept Passable = requires(T &x) { use(x); };
static_assert(!Passable<X>);
