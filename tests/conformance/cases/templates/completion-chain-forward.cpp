/* cf-test
purpose = "The terminal explicit specialization can follow an unused alias."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  using type = typename Chain<N - 1>::type;
};
using Before = Chain<70>;
template<> struct Chain<0> {
  using type = int;
};
int main() { return sizeof(Before::type) + 38; }
