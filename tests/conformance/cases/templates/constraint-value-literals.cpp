/* cf-test
purpose = "Compare the converted integer and floating-point values of non-dependent concept arguments."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
constexpr unsigned limit = 2;
template<class T, unsigned N, double Scale>
concept Fits = (sizeof(T) <= N / Scale);
template<class T>
concept Narrow = Fits<T, limit, 0x1p-1> && (sizeof(T) > 1);
template<class T> requires Fits<T, 1 + 1, 0.5>
constexpr int pick(T) { return 5; }
template<class U> requires Narrow<U>
constexpr int pick(U) { return 37; }
static_assert(pick('x') == 5 && pick(1) == 37);
int main() { return pick('x') + pick(1); }
