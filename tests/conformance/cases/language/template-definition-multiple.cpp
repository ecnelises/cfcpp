/* cf-test
purpose = "Retain both declarators in an inline static declaration."
clauses = ["temp.inst","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct X {
  inline static T n = 20, m = 22;
};
int main() { return X<int>::n + X<int>::m; }
