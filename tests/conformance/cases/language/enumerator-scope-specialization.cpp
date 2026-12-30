/* cf-test
purpose = "Access an earlier enumerator of the current specialization."
clauses = ["basic.lookup.qual", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int N> struct S {
  enum { A = N, B = S<N>::A + 2 };
};
int main() { return S<40>::B; }
