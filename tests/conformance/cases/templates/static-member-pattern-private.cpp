/* cf-test
purpose = "Use the declared private template through the owning class's member."
clauses = ["temp.spec", "class.access"]
mode = "run"
result = 42
*/
struct A {
private:
  template<class T> static constexpr int n = 1;

public:
  template<class T> static constexpr int get() { return n<T>; }
};
template<class T> constexpr int A::n<T *> = 42;
int main() { return A::get<int *>(); }
