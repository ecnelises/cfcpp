/* cf-test
purpose = "Concatenation forms a single identifier from literal and escaped spellings."
clauses = ["lex.name","cpp.concat"]
mode = "run"
result = 42
*/
#define CAT(a,b) a##b
int main(){int 比例=42;return CAT(比,\u4F8B);}
