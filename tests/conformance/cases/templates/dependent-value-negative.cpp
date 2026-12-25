/* cf-test
purpose = "A negative argument and unary minus in its dependent default keep the declared signed int type."
clauses = ["temp.arg.nontype", "temp.param"]
mode = "run"
result = 42
*/
template<int N, int A = -N + 2> struct Number { static constexpr int n = A; };
int main() { return Number<-40>::n; }
