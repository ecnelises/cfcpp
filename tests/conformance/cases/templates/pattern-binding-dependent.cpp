/* cf-test
purpose = "Do not look in a dependent base for an unqualified name bound in the definition."
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
using Key = int;
template<class T> struct Base { static int Key() { return 0; } };
template<class T> struct Model : Base<T> {
  Key value;
};
int main() { return Model<char>{{}, 42}.value; }
