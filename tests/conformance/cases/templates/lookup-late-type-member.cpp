/* cf-test
purpose = "A dependent class qualifier may select a member alias introduced after definition"
clauses = ["temp.res", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> int f() {
  using Value = typename T::Number;
  Value v = 42;
  return v;
}
struct Data { using Number = int; };
int main() { return f<Data>(); }
