/* cf-test
purpose = "Form a constant default using the expression type in a compound requirement."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, int S = sizeof(T)>
concept Just = S == 4;
static_assert(requires(int a) {
  { a } -> Just<>;
});
int main() { return 42; }
