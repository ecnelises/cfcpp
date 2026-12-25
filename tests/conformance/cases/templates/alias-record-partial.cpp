/* cf-test
purpose = "An alias can name an incomplete specialization before the matching partial specialization is declared."
clauses = ["temp.alias", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Choose;
template<class T> using Select = Choose<T *>;
using Before = Select<int>;
template<class T> struct Choose { int n = 0; };
template<class T> struct Choose<T *> { int n = 42; };
int main() { return Before{}.n; }
