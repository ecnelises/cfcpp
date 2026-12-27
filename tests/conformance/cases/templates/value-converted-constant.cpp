/* cf-test
purpose = "Allow qualification, array and function decay, noexcept removal and null pointer conversions in constant template arguments."
clauses = ["temp.arg.nontype", "expr.const", "conv.array", "conv.fctptr", "conv.qual"]
mode = "run"
result = 42
*/
int data[2] = {11, 12};
int add() noexcept { return 13; }
struct Row { int n; };
template<const int *P> int load() { return P ? *P : 1; }
template<int (*Fn)()> int call() { return Fn(); }
template<const int Row::*P> int read(Row r) { return P ? r.*P : 2; }
int main() {
  return load<data>() + load<nullptr>() + call<add>() +
         read<&Row::n>({15}) + read<nullptr>({0});
}
