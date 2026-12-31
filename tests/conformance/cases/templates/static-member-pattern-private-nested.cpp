/* cf-test
purpose = "Retain the private template inside a nested class."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
struct O {
  struct A {
  private:
    template<class T> static constexpr int n = 1;

  public:
    template<class T> static constexpr int get() { return n<T>; }
  };
};
template<class T> constexpr int O::A::n<T *> = 42;
int main() { return O::A::get<int *>(); }
