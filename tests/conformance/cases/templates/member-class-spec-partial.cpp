/* cf-test
purpose = "Partially specialize a member class template of an implicitly instantiated enclosing class template."
clauses = ["temp.spec", "temp.expl.spec", "temp.mem"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T> struct Outer {
  template <class U> struct Inner {
    static constexpr int value = 1;
  };
};
template <> template <class U> struct Outer<int>::Inner<U *> {
  static constexpr int value = 40;
};
int main() {
  return Outer<int>::Inner<int *>::value + Outer<int>::Inner<int>::value +
         Outer<long>::Inner<int *>::value;
}
