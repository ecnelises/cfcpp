/* cf-test
purpose = "Initialize inline data only for the specialization that uses it."
clauses = ["temp.inst","basic.start.dynamic"]
mode = "run"
result = 42
*/
int calls;
template <class T> struct X {
  inline static int id = ++calls;
};
int main() {
  X<char> c;
  int n = X<int>::id;
  return n + calls + 40;
}
