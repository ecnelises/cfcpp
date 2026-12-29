/* cf-test
purpose = "Copy the subobject after the class argument is complete."
clauses = ["class.copy.ctor"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  M() {}
  M(const M &) { T t; }
};
struct O {
  M<T> m;
  O() = default;
  O(const O &) = default;
};
struct T {
  int n = 42;
};
int main() {
  O o;
  O p(o);
  return 42;
}
