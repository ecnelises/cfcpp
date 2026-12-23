/* cf-test
purpose = "A supplied aggregate element suppresses instantiation of its member default"
clauses = ["temp.inst","dcl.init.aggr"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Box {
  int n = T::absent;
};
int main() {
  Box<int> b{42};
  return b.n;
}
