/* cf-test
purpose = "Compute layout through an embedded class template specialization."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  Chain<N - 1> x;
};
template<> struct Chain<0> {
  int x;
};
int main() { return sizeof(Chain<84>) + 38; }
