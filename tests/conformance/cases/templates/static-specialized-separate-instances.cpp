/* cf-test
purpose = "Apply a specialized initializer only to the matching class arguments."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct O {
  static T n;
};
template<class T> T O<T>::n = 1;
using X = O<int>;
template<> int X::n = 41;
int main() { return X::n + O<char>::n; }
