/* cf-test
purpose = "Permit UTF-8 string initialization of a unsigned char array starting in C++23."
clauses = ["dcl.init.string"]
mode = "diagnose"
[cxx20]
mode = "diagnose"
code = "E.init.string"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
int main(){unsigned char a[]={u8"é"};return a[0]==195&&a[1]==169&&a[2]==0?42:0;} // cf-fail
