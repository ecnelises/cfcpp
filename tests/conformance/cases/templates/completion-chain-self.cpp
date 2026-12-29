/* cf-test
purpose = "A pointer through an alias of the current specialization can refer to its object."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Chain {
  using I = Chain<T>;
  I *next;
};
int main() {
  Chain<int> p{&p};
  return p.next == &p ? 42 : 1;
}
