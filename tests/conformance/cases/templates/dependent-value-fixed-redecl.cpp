/* cf-test
purpose = "Equivalent nondependent integer expressions identify the same specialization on alias redeclaration."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.type"]
mode = "run"
result = 42
*/
template<int N> struct Row { char bytes[N]; };
template<class T> using Fixed = Row<6 * 7>;
template<class U> using Fixed = Row<42>;
int main() { return sizeof(Fixed<int>); }
