/* cf-test
purpose = "Preserve a left-associated dependent expression when composing two concept arguments."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
template<int N> concept Positive = (N > 0);
template<int N> concept Next = Positive<N + 1>;
template<int N> concept Larger = Next<N + 1> && true;
template<int N> requires Positive<N + 1 + 1>
constexpr int value() { return 1; }
template<int M> requires Larger<M>
constexpr int value() { return 42; }
static_assert(value<1>() == 42);
int main() { return value<0>(); }
