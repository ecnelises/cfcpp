/* cf-test
purpose = "Move the subobject after completing its class argument."
clauses = ["class.copy.ctor"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  M() {}
  M(M &&) { T t; }
};
struct O {
  M<T> m;
  O() = default;
  O(O &&) = default;
};
struct T {
  int n = 42;
};
int main() {
  O o;
  O p(static_cast<O &&>(o));
  return 42;
}
