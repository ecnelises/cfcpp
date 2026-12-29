/* cf-test
purpose = "Form a method parameter from a nested type of the preceding specialization."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  using type = int;
  int f(typename Chain<N - 1>::type a) { return a; }
};
template<> struct Chain<0> {
  using type = int;
};
int main() { return Chain<56>{}.f(42); }
