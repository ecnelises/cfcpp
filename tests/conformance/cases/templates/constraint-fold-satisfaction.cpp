/* cf-test
purpose = "Distinguish atomic logical fold substitution from C++26 elementwise satisfaction, including empty, unary, binary and nested forms."
clauses = ["temp.constr.atomic", "temp.constr.normal", "temp.variadic"]
mode = "run"
result = 42
[cxx26]
clauses = ["temp.constr.atomic", "temp.constr.normal", "temp.variadic", "temp.constr.fold"]
*/
template<class... Ts> concept Any = (Ts::ok || ...);
template<class... Ts> concept All = (... && Ts::ok);
template<class... Ts> concept Init = (true || ... || Ts::ok);
template<class... Ts> concept Tail = (Ts::ok || ... || true);
template<class... Ts> concept SomeBoth = ((Ts::ok && Ts::check) || ...);

struct Yes { static constexpr bool ok = true, check = true; };
struct No { static constexpr bool ok = false; };
struct Missing {};
struct NonBool { static constexpr int ok = 1; };

constexpr bool per_element = __cplusplus > 202302L;
static_assert(All<> && !Any<> && Init<> && Tail<>);
static_assert(Any<Yes, Missing> == per_element);
static_assert(Any<Missing, Yes> == per_element);
static_assert(Init<Missing> == per_element);
static_assert(Tail<Missing> == per_element);
static_assert(SomeBoth<No, Yes, Missing> == per_element);
static_assert(!All<Missing, Yes> && !Any<Missing, No>);
static_assert(Any<Yes, NonBool> && !All<No, NonBool>);
int main() { return 42; }
