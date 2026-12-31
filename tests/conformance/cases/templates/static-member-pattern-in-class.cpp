/* cf-test
purpose = "Preserve an in-class partial specialization."
clauses = ["temp.spec", "temp.mem"]
mode = "run"
result = 42
*/
struct A {
  template<class T> static constexpr int n = 1;
  template<class T> static constexpr int n<T *> = 42;
};
int main() { return A::n<int *>; }
