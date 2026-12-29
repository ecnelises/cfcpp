/* cf-test
purpose = "Check member cleanup in an otherwise empty constructor."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  ~M() { T t; }
};
struct O {
  M<T> m;
  O() {}
};
struct T {
  int n = 42;
};
int main() {
  O o;
  return 42;
}
