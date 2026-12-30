/* cf-test
purpose = "Deduce the incomplete nested class through a pointer before instantiating the body."
clauses = ["temp.point", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T *) { return T::value; }
struct Container {
  struct Key;
  inline static int n = read((Key *)0);
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
