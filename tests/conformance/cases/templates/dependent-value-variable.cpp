/* cf-test
purpose = "A variable template computes only omitted constant arguments and reuses the canonical specialization."
clauses = ["temp.arg.nontype", "temp.param", "temp.inst"]
mode = "run"
result = 42
*/
template<int N, int A = N * 2, int B = 2 + A> inline int value = B;
int main() { return &value<20> == &value<20, 40, 42> ? value<20> : 1; }
