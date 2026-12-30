/* cf-test
purpose = "Instantiate a class using the requested type argument."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int n = sizeof(T) + 38;
};
template<class T> constexpr A<T> x;
int main() { return x<int>.n; }
