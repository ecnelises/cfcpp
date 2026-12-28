/* cf-test
purpose = "Check the C++26 pack indexing boundary in a type alias."
clauses = ["temp.variadic"]
[cxx20]
mode = "diagnose"
code = "E.version"
[cxx23]
mode = "diagnose"
code = "E.version"
[cxx26]
clauses = ["temp.variadic", "dcl.type.pack.index"]
mode = "run"
result = 42
*/
template<class... T> using First = T...[0]; // cf-fail

int main() { return sizeof(First<char>) + 41; }
