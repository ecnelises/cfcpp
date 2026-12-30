/* cf-test
purpose = "Complete two requested specializations independently."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> extern T v;
int f() { return v<int> + v<char>; }
template<class U> U v = 21;
int main() { return f(); }
