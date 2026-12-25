/* cf-test
purpose = "A specialization compares dependent integer expressions after rebinding template parameters in a nested alias."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.over.link"]
mode = "run"
result = 42
*/
template<int X, int Y> struct Code { static constexpr int value = X - Y; };
template<int A, int B> using Subtract = Code<B, A>;
template<int N> using Result = Subtract<N - 1, N * 2>;
template<int M> using Result = Code<M * 2, M - 1>;
int main() { return Result<41>::value; }
