/* cf-test
purpose = "Opposite second standard conversions leave lists, nested lists and array arguments indistinguishable under either permutation."
clauses = ["over.ics.list", "over.ics.rank", "expr.prim.req"]
mode = "run"
result = 42
*/
#include <initializer_list>

struct A { operator int() const { return 12; } };
struct B { operator long() const { return 30; } };
void select(std::initializer_list<int>);
void select(std::initializer_list<long>);
void nested(std::initializer_list<std::initializer_list<int>>);
void nested(std::initializer_list<std::initializer_list<long>>);
void array(const int (&)[2]);
void array(const long (&)[2]);

template<class X, class Y>
concept Selected = requires(X x, Y y) { select({x, y}); };
template<class X, class Y>
concept Nested = requires(X x, Y y) { nested({{x}, {y}}); };
template<class X, class Y>
concept Array = requires(X x, Y y) { array({x, y}); };
static_assert(Selected<A, A> && Selected<B, B>);
static_assert(!Selected<A, B> && !Selected<B, A>);
static_assert(Nested<A, A> && !Nested<A, B> && !Nested<B, A>);
static_assert(Array<B, B> && !Array<A, B> && !Array<B, A>);

int main() { return 42; }
