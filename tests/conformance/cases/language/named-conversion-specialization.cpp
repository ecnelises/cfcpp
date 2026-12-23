/* cf-test
purpose = "Name a conversion to a class template specialization."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct N {
  T n;
};
struct X {
  operator N<int>() const { return N<int>{42}; }
};
int main() {
  X x;
  return x.operator N<int>().n;
}
