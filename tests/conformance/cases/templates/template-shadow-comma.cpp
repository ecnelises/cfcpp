/* cf-test
purpose = "A comma inside a template-id does not introduce another local declarator."
clauses = ["temp.local"]
mode = "constexpr"
*/
template<int N, int M> constexpr int sum = N + M;
template<int N, int M> constexpr int read() {
  int value = sum<N, M>, offset = 1;
  return value + offset;
}
static_assert(read<40, 1>() == 42);
