/* cf-test
purpose = "Permit UTF-8 string initialization of a char array starting in C++23."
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
int main(){char a[]=u8"é";return sizeof(a)==3&&static_cast<unsigned char>(a[0])==195?42:0;} // cf-fail
