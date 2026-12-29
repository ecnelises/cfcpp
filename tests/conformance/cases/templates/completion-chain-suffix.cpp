/* cf-test
purpose = "Reuse a previously completed chain without counting it again."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  using type = typename Chain<N - 1>::type;
};
template<> struct Chain<0> {
  using type = int;
};
int main() { return sizeof(Chain<68>::type) + sizeof(Chain<84>::type) + 34; }
