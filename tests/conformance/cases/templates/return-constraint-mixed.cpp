/* cf-test
purpose = "A fixed argument must stay in place before an expansion of zero or more value arguments."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, int I, int... Ns>
concept Check = sizeof(T) == I && sizeof...(Ns) == 0;
template<int... Ns>
concept Pass = requires(int x) {
  { x } -> Check<4, Ns...>;
};
static_assert(Pass<> && !Pass<1>);
int main() { return 42; }
