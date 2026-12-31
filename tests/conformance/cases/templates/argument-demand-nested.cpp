/* cf-test
purpose = "Use an omitted argument that invokes another default after completing its type."
clauses = ["temp.inst", "dcl.fct.default", "expr.call"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Forward;
int run(int value = read<Forward>()) { return value; }
int outer(int value = run()) { return value; }
struct Forward { static constexpr int value = 42; };
int main() { return outer(); }
