/* cf-test
purpose = "Reuse a specialization that has already been implicitly instantiated."
clauses = ["temp.explicit", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
int f() { return v<int>; }
template int v<int>;
int main() { return f(); }
