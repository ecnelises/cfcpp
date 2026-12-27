/* cf-test
purpose = "Explicitly specialize a member class template of a non-template class."
clauses = ["temp.expl.spec", "temp.mem"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
struct Outer {
  template <class T> struct Inner {
    static constexpr int value = 1;
  };
};
template <> struct Outer::Inner<int> {
  static constexpr int value = 40;
};
int main() {
  return Outer::Inner<int>::value + Outer::Inner<long>::value +
         Outer::Inner<char>::value;
}
