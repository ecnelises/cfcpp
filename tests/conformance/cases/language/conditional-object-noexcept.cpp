/* cf-test
purpose = "The exception specification includes a possible transfer in either arm."
clauses = ["expr.cond", "except.spec", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct X {
  X() noexcept {}
  X(const X &) {}
  X(X &&) noexcept {}
};
X x, y;
static_assert(!noexcept(true ? x : X{}));
static_assert(!noexcept(true ? X{} : x));
static_assert(noexcept(true ? x : y));
static_assert(noexcept(true ? static_cast<X &&>(x) : X{}));
int main() { return 42; }
