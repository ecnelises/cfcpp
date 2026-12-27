/* cf-test
purpose = "Mapping two parameters must retain which side of a subtraction receives the compound expression."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int A, int B> concept Pos = (A - B > 0);
template<int N, int M, int K> requires Pos<N - M, K>
int pick() { return 1; }
template<int N, int M, int K> requires (Pos<N, M - K> && true)
int pick() { return 42; }
int main() { return pick<9, 3, 2>(); } // cf-fail
