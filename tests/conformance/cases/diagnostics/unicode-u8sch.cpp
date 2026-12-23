/* cf-test
purpose = "UTF-8 literals cannot initialize signed char arrays."
clauses = ["dcl.init.string"]
mode = "diagnose"
code = "E.init.string"
*/
int main(){signed char a[]=u8"*";return a[0];} // cf-fail
