/* cf-test
purpose = "Finding a static class member by ordinary lookup suppresses an otherwise viable namespace function."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace data { struct N{}; int read(N){return 1;} }
struct Box {
    static int read(data::N){return 42;}
    int f(){return read(data::N{});}
};
int main(){return Box{}.f();}
