/* cf-test
purpose = "A qualified instantiation in an enclosing namespace finds the primary template"
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "run"
result = 42
*/
namespace Outer {
template<class T> int f(T n) { return n; }
template<class T> int g(T n) { return n; }
}
template int Outer::f(int);
template int Outer::g<long>(long);
int main() {return Outer::f(40) + Outer::g(2L);}
