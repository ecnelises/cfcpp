/* cf-test
purpose = "A class type in the namespace also loses ordinary lookup to a prior non-type member."
clauses = ["basic.lookup.unqual", "temp.res"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct Key { int value; };
template<class T> struct Box {
  static int Key() { return 0; }
  Key data; // cf-fail
};
int main() { return sizeof(Box<char>) ? 42 : 0; }
