/* cf-test
purpose = "Preserve matching for an explicit specialization."
clauses = ["dcl.meaning", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> int f(T) { return 0; }
template<> int ::f<int>(int) { return 42; }
int main() { return f(0); }
