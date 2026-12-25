/* cf-test
purpose = "A fixed incomplete class in an alias default keeps its declaration when an inner spelling shadows it"
clauses = ["temp.alias", "temp.param", "temp.res"]
mode = "run"
result = 42
*/
namespace a {
struct Row;
template<class T = Row> using Ptr = T *;
template<class> using Fixed = a::Row *;
template<class X> using Fixed = ::a::Row *;
struct Row { int n; };
}
namespace b {
struct Row { int m; };
int test(a::Fixed<Row> r) { a::Ptr<> p = r; return p->n; }
}
int main(){a::Row r{42}; return b::test(&r);}
