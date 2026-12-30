/* cf-test
purpose = "An empty parameter list still declares a template with an explicit type argument."
clauses = ["dcl.meaning", "temp.arg.explicit"]
mode = "run"
result = 42
*/
template<class T> int(f)() { return sizeof(T) + 38; }
int main() { return f<int>(); }
