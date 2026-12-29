/* cf-test
purpose = "Resolve a chain of nested aliases down to an explicit specialization."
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
int main() { return sizeof(Chain<72>::type) + 38; }
