/* cf-test
purpose = "An indirect base contributes its hidden friend."
clauses = ["basic.lookup.argdep", "temp.inst"]
mode = "run"
result = 42
*/
namespace a { template<class T> struct Base { friend int f(Base){return 42;} }; }
struct Mid:a::Base<int> {};struct D:Mid{};
int main(){ D d; return f(d); }
