/* cf-test
purpose = "A static data member definition cannot omit the alignment in its in-class declaration."
clauses = ["dcl.align", "class.static.data"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
struct Block { alignas(8) static int value; };
int Block::value; // cf-fail
