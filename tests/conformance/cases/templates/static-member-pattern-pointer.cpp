/* cf-test
purpose = "Choose a pointer specialization without changing a primary instantiation."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
struct A {
  template<class T> static constexpr int n = 1;
};
template<class T> constexpr int A::n<T *> = 42;
int main() { return A::n<int *> + A::n<int> - 1; }
