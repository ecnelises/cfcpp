/* cf-test
purpose = "Deduce an outer bound while instantiating the element class."
clauses = ["temp.inst", "dcl.array"]
mode = "run"
result = 42
*/
template<class T> struct X;
using A = X<int>[];
template<class T> struct alignas(16) X {
  T n;
};
A a = {{40}, {2}};
int main() { return a[0].n + a[1].n; }
