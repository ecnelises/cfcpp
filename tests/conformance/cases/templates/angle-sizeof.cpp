/* cf-test
purpose = "A relational operator following a sizeof expression does not nest a template argument list"
clauses = ["temp.names", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<bool, class T> struct Enable {};
template<class T> struct Enable<true,T> { using type = T; };
template<bool B, class T> using If = typename Enable<B,T>::type;
template<class To, class From>
If<sizeof(typename From::type) < sizeof(To), To> widen(From f) {return f.n;}
struct C {using type = char; char n;};
int main(){return widen<int>(C{42});}
