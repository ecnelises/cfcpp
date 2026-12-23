/* cf-test
purpose = "Preprocessing and C++ lookup share the same identifier character decoding."
clauses = ["lex.name","cpp.replace"]
mode = "run"
result = 42
years = [23,26]
*/
#define \N{GREEK SMALL LETTER PI} 42
int main(){return π;}
