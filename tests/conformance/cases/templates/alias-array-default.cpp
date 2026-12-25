/* cf-test
purpose = "Instantiate an array of a class template specialization with a dependent default bound"
clauses = ["temp.alias", "temp.param", "temp.inst", "dcl.array"]
mode = "run"
result = 42
*/
template<class T> struct Cell { T value; };
template<class T,int N, int M = N * 2> using Batch = Cell<T>[M];
int main(){ Batch<int,2> x{}; x[3].value=42; return x[3].value; }
