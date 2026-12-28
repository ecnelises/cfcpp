/* cf-test
purpose = "Bind lvalue and rvalue references to a non-throwing function without losing identity."
clauses = ["dcl.init.ref", "conv.fctptr", "except.spec"]
mode = "run"
result = 42
*/
using Plain = int(int);
constexpr int read(int n) noexcept { return n + 1; }
constexpr Plain &bound = read;
constexpr Plain &&other = read;
constexpr int apply(Plain &fn, int value) { return fn(value); }
static_assert(&bound == &read && &other == &read);
static_assert(!noexcept(bound(1)) && noexcept(read(1)));
static_assert(apply(read, 41) == 42);

int main() {
  Plain &a = read;
  Plain &&b = read;
  if (&a != &b)
    return 1;
  return a(20) + b(20);
}
