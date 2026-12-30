/* cf-test
purpose = "Defer an implicitly instantiated constructor initializer that needs a completed class."
clauses = ["temp.inst", "class.base.init"]
mode = "run"
result = 42
*/
struct Holder {
  int n;
  template<class T> Holder(T *) : n(T::value) {}
};
struct Container {
  struct Key;
  inline static int n = Holder((Key *)0).n;
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
