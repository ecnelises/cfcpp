/* cf-test
purpose = "Preserve the explicit instantiation path for a leading scope operator."
clauses = ["dcl.meaning", "temp.explicit"]
mode = "run"
result = 42
*/
template<class T> int f(T) { return 42; }
template int ::f(int);
int main() { return f(0); }
