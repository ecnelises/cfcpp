/* cf-test
purpose = "A virtual call with a known dynamic type is permitted in a constant expression."
clauses = ["class.virtual","expr.const"]
mode = "constexpr"
*/
struct A { virtual constexpr int get() const { return 1; } };
struct B : A { constexpr int get() const override { return 42; } };
constexpr int read(const A& a) { return a.get(); }
constexpr B b{};
static_assert(read(b) == 42);
