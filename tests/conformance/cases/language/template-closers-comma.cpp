/* cf-test
purpose = "Split an outer argument list after a nested pair of closing angles."
clauses = ["temp.names"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  static constexpr int value = 42;
};
template <class A, class B> struct P {
  static constexpr int value = A::value + B::value;
};
int main() { return P<Box<Box<int>>, Box<Box<long>>>::value / 2; }
