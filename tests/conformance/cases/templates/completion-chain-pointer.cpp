/* cf-test
purpose = "A field pointing to a different specialization leaves that class incomplete."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  Chain<N + 1> *next;
};
int main() {
  Chain<0> p{};
  return p.next ? 1 : 42;
}
