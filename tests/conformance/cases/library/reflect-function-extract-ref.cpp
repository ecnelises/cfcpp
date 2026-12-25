/* cf-test
purpose = "Extracting a function reference reports a reflection exception without an object pointer conversion"
clauses = ["meta.reflection.extract", "meta.reflection.exception"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
constexpr int f(int n) {return n + 2;}
using F = int(int);
consteval int check() {
  try {
    extract<F&>(reflect_function(f));
  } catch(const std::meta::exception& e) {
    if (e.from() == ^^extract<F&>)
      return extract<F*>(^^f)(40);
  }
  return 0;
}
int main(){return check();}
