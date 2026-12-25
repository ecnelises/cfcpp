/* cf-test
purpose = "Instantiate mixed aliases containing arithmetic and type declarators and compare the class identity with a written template-id."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.inst"]
mode = "run"
result = 42
*/
template<class T, int N> struct Row { T data[N]; };
template<int N, class T> using Inner = Row<T, N * 2>;
template<int M> using Outer = const Inner<M + 1, char> &;
static_assert(sizeof(Outer<20>) == 42);
int main() {
  Row<char, 42> x{};
  Outer<20> y = x;
  return &x == &y ? sizeof(y) : 0;
}
