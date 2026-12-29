/* cf-test
purpose = "A visible object hides an ordinary enumeration name."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
enum E { ok = 42 };
int E;
struct X {
  E e; // cf-fail
};
int main() { return X{ok}.e; }
