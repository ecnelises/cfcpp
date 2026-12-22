/* cf-test
purpose = "Global qualification disables argument-dependent lookup."
clauses = ["basic.lookup.argdep","basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace data { struct N {}; int read(N){return 0;} }
template<class T> int read(T){return 42;}
int main(){return ::read(data::N{});}
