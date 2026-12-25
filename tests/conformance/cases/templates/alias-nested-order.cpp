/* cf-test
purpose = "Nested calls use positional argument bindings even when two aliases reverse their parameters."
clauses = ["temp.alias", "temp.arg.type"]
mode = "run"
result = 42
*/
template<class X, class Y> using First = X;
template<class U, class V> using Reverse = First<V, U>;
template<class T> using Select = Reverse<void, Reverse<char, T &>>;
int main() {
  int n = 41;
  Select<int> view = n;
  ++view;
  return n;
}
