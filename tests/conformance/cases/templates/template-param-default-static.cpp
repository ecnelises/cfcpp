/* cf-test
purpose = "Apply a definition-local default while instantiating a static member."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class T> struct Box {
  T value;
};
template <template <class = float> class TT> struct A {
  static int n;
};
template <template <class = char> class T> int A<T>::n = sizeof(T<>);
int main() { return A<Box>::n + 41; }
