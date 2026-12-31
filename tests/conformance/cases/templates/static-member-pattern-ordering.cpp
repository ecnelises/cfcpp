/* cf-test
purpose = "Prefer a pointer to const when ordering two pointer patterns."
clauses = ["temp.spec", "temp.deduct.partial"]
mode = "run"
result = 42
*/
struct A {
  template<class> static constexpr int n = 0;
};
template<class T> constexpr int A::n<T *> = 4;
template<class T> constexpr int A::n<const T *> = 38;
int main() { return A::n<int *> + A::n<const int *>; }
