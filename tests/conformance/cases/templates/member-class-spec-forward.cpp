/* cf-test
purpose = "Forward declare an explicit specialization of a nested member class template before defining it."
clauses = ["temp.expl.spec", "temp.mem"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T> struct Outer {
  template <class U> struct Inner {
    static constexpr int value = 1;
  };
};
template <> template <> struct Outer<int>::Inner<long>;
Outer<int>::Inner<long> *ptr = nullptr;
template <> template <> struct Outer<int>::Inner<long> {
  static constexpr int value = 41;
};
int main() {
  return Outer<int>::Inner<long>::value + Outer<int>::Inner<int>::value;
}
