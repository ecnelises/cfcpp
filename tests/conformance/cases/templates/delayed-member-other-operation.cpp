/* cf-test
purpose = "Object creation alone need not instantiate unrelated methods."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  void unused() { T t; }
};
struct O {
  M<T> m;
  O() = default;
};
int main() {
  O o;
  return 42;
}
