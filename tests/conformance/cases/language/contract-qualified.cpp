/* cf-test
purpose = "Retain declared types and qualify the expressions for this, parameters and the result binding."
clauses = ["dcl.contract.res", "expr.prim.id.unqual", "expr.prim.this", "dcl.type.decltype"]
mode = "run"
result = 42
years = [26]
*/
#include <type_traits>
struct S {
  int n;
  int read(int x) pre((std::is_same_v<decltype(this), const S *>))
      pre((std::is_same_v<decltype(x), int>))
          pre((std::is_same_v<decltype((x)), const int &>))
              post(r : (std::is_same_v<decltype(r), int>
                            &&std::is_same_v<decltype((r)), const int &>)) {
    return n + x;
  }
};
int main() { return S{39}.read(3); }
