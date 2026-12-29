/* cf-test
purpose = "Default construction does not require an unused move operation."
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
int main() {
  O o;
  return 42;
}
