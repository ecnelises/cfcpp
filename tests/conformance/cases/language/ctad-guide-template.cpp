/* cf-test
purpose = "A template guide can infer its argument through a pointer parameter."
clauses = ["temp.deduct.guide"]
mode = "constexpr"
*/
template<class T> struct View { const T* p; };
template<class U> View(const U*) -> View<U>;
constexpr int x = 42;
constexpr View v{&x};
static_assert(*v.p == 42);
