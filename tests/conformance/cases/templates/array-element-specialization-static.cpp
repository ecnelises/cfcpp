/* cf-test
purpose = "Complete the member element at the static member definition."
clauses = ["temp.inst", "class.static.data"]
mode = "run"
result = 42
*/
template<class T> struct X;
struct Y {
  static X<int> a[2];
};
template<class T> struct alignas(16) X {
  T n;
};
X<int> Y::a[2] = {{40}, {2}};
int main() { return Y::a[0].n + Y::a[1].n; }
