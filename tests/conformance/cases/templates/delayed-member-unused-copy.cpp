/* cf-test
purpose = "The declaration of a defaulted copy constructor alone does not call it."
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
int main() { return 42; }
