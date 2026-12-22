/* cf-test
purpose = "For otherwise identical viable specializations an explicitly supplied first argument does not hide the fixed parameter."
clauses = ["temp.deduct.partial","temp.func.order"]
mode = "constexpr"
*/
template <class T> constexpr int order(T &&) { return 42; }
template <class T, class... U> constexpr int order(U &&...) { return 0; }
static_assert(order<int>(42) == 42);
static_assert(order<int>() == 0);
static_assert(order<int>(1, 2) == 0);
