/* cf-test
purpose = "Form a return type after recursively declaring its class members."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  using type = int;
  typename Chain<N - 1>::type f() { return 42; }
};
template<> struct Chain<0> {
  using type = int;
};
int main() { return Chain<64>{}.f(); }
