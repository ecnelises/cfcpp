/* cf-test
purpose = "A conversion through a writable intermediate pointer could discard const"
clauses = ["conv.qual"]
mode = "diagnose"
code = "E.type.conversion"
*/
void f(int** p){const int** q=p;} // cf-fail
