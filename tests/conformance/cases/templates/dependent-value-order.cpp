/* cf-test
purpose = "Subtraction and division associate to the left when built from dependent operands."
clauses = ["temp.arg.nontype", "temp.param"]
mode = "run"
result = 42
*/
template<int N, int M = N - 5 - 3, int K = M / 2 / 3> struct Number {
  static constexpr int value = K;
};
int main() { return Number<260>::value; }
