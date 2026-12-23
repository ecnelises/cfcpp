/* cf-test
purpose = "Accept an explicit object parameter only from C++23 onward"
clauses = ["dcl.fct"]
mode = "diagnose"
[cxx20]
mode = "diagnose"
code = "E.version"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
struct S {
  int answer(this S) { return 42; } // cf-fail
};
int main() { return S{}.answer(); }
