/* cf-test
purpose = "An omitted type argument can depend on a preceding value and the target's default has a different parameter scope."
clauses = ["temp.arg.nontype", "temp.param", "temp.inst"]
mode = "run"
result = 42
*/
template<class T, int N, int M = N + 2> struct Row { T bytes[M]; };
template<int M, class T = Row<char, 2 * M>> struct Message { T payload; };
int main() {
  Message<20> x{};
  Row<char, 40, 42> &r = x.payload;
  return sizeof(r);
}
