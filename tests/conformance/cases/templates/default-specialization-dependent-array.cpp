/* cf-test
purpose = "Initialize two elements of a class specialization."
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int n = sizeof(T) + 38;
};
template<class T> constexpr A<T> arr[2];
int main() { return arr<int>[1].n; }
