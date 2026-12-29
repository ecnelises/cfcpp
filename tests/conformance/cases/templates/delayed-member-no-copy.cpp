/* cf-test
purpose = "Default construction does not require an unused copy operation."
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
int main() {
  O o;
  return 42;
}
