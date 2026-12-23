/* cf-test
purpose = "Non-ASCII numeric escapes encode one code unit directly."
clauses = ["lex.ccon"]
mode = "run"
result = 42
*/
int main(){return u8'\xff'==255&&u'\xffff'==65535?42:0;}
