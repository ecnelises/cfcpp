/* cf-test
purpose = "The implementation packs two ordinary characters into an int in source order."
clauses = ["lex.ccon"]
mode = "run"
result = 42
*/
int main(){return 'AB'==0x4142&&sizeof('AB')==sizeof(int)?42:0;}
