/* cf-test
purpose = "Default template arguments apply to both the enclosing and nested class template-ids in an explicit specialization."
clauses = ["temp.expl.spec", "temp.param", "temp.mem"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T = int> struct Outer {
  template <class U = T> struct Inner {
    static constexpr int value = 1;
  };
};
template <> template <> struct Outer<>::Inner<> {
  static constexpr int value = 20;
};
template <> template <> struct Outer<long>::Inner<> {
  static constexpr int value = 21;
};
int main() {
  return Outer<int>::Inner<int>::value + Outer<long>::Inner<long>::value +
         Outer<int>::Inner<long>::value;
}
