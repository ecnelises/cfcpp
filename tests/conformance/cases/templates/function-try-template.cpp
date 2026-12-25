/* cf-test
purpose = "Substitute the parameter and handler types of a function template and keep the next declaration intact"
clauses = ["except.handle", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int attempt(T x) try {
  throw x;
} catch (const T& v) { return v; }
int extra() { return 2; }
int main() { return attempt(40) + extra(); }
