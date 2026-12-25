/* cf-test
purpose = "A static data member of an explicit class specialization has an ordinary definition."
clauses = ["temp.expl.spec", "class.static.data"]
mode = "run"
result = 42
*/
template<class T> struct Count;
template<> struct Count<int> { static int n; };
int Count<int>::n = 42;
int main() { return Count<int>::n; }
