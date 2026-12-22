/* cf-test
purpose = "An explicit template argument list is parsed when ordinary lookup sees only a non-template function."
clauses = ["basic.lookup.argdep","temp.names"]
mode = "run"
result = 42
*/
void read();
namespace data { struct N {}; template<int I> int read(N) { return I; } }
int main(){ return read<42>(data::N{}); }
