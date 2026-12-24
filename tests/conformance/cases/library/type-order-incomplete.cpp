/* cf-test
purpose = "Compare incomplete types and function parameters without completing classes"
clauses = ["compare.type"]
mode = "run"
result = 42
years = [26]
*/
#include <compare>
struct X;
template <class T> struct Box;
using std::type_order_v;
static_assert(type_order_v<X, X> == 0);
static_assert(type_order_v<X, const X> != 0);
static_assert((type_order_v<int, double> < 0) ==
              (type_order_v<double, int> > 0));
static_assert((type_order_v<int, double> < 0) ==
              (type_order_v<Box<int>, Box<double>> < 0));
static_assert((type_order_v<int, double> < 0) ==
              (type_order_v<void(int, bool), void(double, int)> < 0));
int main() { return std::type_order<X &, X &>{}() == 0 ? 42 : 0; }
