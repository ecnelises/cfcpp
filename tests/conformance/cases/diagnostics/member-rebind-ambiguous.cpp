/* cf-test
purpose = "An unqualified type in an out-of-class definition cannot bypass ambiguity between non-dependent bases by renaming the parameter."
clauses = ["temp.local", "temp.mem", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
struct Left { using X = int; };
struct Right { using X = short; };
template<class T> struct Value : Left, Right { int read(); };
template<class X> int Value<X>::read() {
  X item = 42; // cf-fail
  return item;
}
int main() { Value<int> value; return value.read(); }
