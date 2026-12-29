/* cf-test
purpose = "A pointer does not instantiate an unneeded class definition."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  using type = typename Chain<N + 1>::type;
};
int main() {
  Chain<0> *p = nullptr;
  return p ? 1 : 42;
}
