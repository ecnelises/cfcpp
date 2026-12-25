/* cf-test
purpose = "Two incomplete class templates that exchange parameter names keep disjoint pending bindings."
clauses = ["temp.inst", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class U> struct Left;
template<class T, class U> struct Right;
using L = Left<int, char>;
using R = Right<char, int>;
template<class U, class T> struct Right { T n; };
template<class A, class B> struct Left { A n; };
int main() { L x{40}; R y{2}; return x.n + y.n; }
