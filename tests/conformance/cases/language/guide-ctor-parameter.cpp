/* cf-test
purpose = "Keep the name of an implicit guide parameter in a trailing constraint."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  constexpr Box(T x) noexcept
    requires(sizeof(x) > 4)
  {}
};
template <class T>
concept Works = requires(T t) { Box(t); };
static_assert(!Works<int>);
static_assert(Works<long long>);
int main() { return 42; }
