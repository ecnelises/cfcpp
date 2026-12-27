/* cf-test
purpose = "Two nested mappings with different subtraction trees must remain ambiguous."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V> concept IsPositive = (V > 0);
template<int A, int B> concept Pos = IsPositive<A - B>;
template<int N, int M, int K> requires Pos<N - M, K>
int pick() { return 1; }
template<int N, int M, int K> requires (Pos<N, M - K> && true)
int pick() { return 42; }
int main() { return pick<9, 3, 2>(); } // cf-fail
