/* cf-test
purpose = "Instantiating dependent base clauses honors an explicit base specialization."
clauses = ["temp.inst","class.derived"]
mode = "run"
result = 42
*/
template <class T> struct X;
template <class T> struct Y : X<T> {
  int i;
};
template <> struct X<int> {
  int n;
};
struct D : Y<int> {};
int main() {
  D d{{{42}, 1}};
  return d.n;
}
