/* cf-test
purpose = "Prefer the nearer class in reference and member pointer conversions."
clauses = ["over.ics.rank", "conv.mem"]
mode = "run"
result = 42
*/
struct A {
  int x;
};
struct B : A {};
struct C : B {};
constexpr int f(int B::*) { return 42; }
constexpr int f(int C::*) { return 0; }
static_assert(f(&A::x) == 42);
constexpr int g(const int A::*) { return 42; }
constexpr int g(const volatile int A::*) { return 0; }
static_assert(g(&A::x) == 42);
constexpr int h(const B &) { return 42; }
constexpr int h(const A &) { return 0; }
static_assert(h(C{}) == 42);
int main() { return f(&A::x); }
